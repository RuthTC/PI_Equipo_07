#include <Arduino.h>
#include <Wire.h>

#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include <sys/time.h>
#include <math.h>

#include "config.h"
#include "google_roots.h"

#include <Adafruit_GFX.h>
#include <Adafruit_SH110X.h>

#include <OneWire.h>
#include <DallasTemperature.h>

// ============================================
// COMPOSTECH - ESP32 DEVKIT V1
// ============================================

// SENSORES
#define HUMEDAD_MEDIA     34
#define HUMEDAD_INFERIOR  35
#define MQ135_PIN         32
#define P45_PIN           18
#define DS18B20_PIN       4

// OLED I2C
#define OLED_SDA 19
#define OLED_SCL 22
#define OLED_DIR 0x3C

// VENTILADORES
#define VENTILADOR_1 23
#define VENTILADOR_2 21

// TIEMPOS
const unsigned long INTERVALO_LECTURA = 1000;

// ============================================
// PARAMETROS MQ135 (NH3 en ppm)
// ============================================
const float MQ135_VC_V = 4.88f;
const float MQ135_RL_KOHM = 2.0f;
const float MQ135_DIV_SUP_KOHM = 1.0f;
const float MQ135_DIV_INF_KOHM = 2.0f;
const float MQ135_AO_REFERENCIA_V = 0.40f;
const float MQ135_RATIO_AIRE = 3.6f;
const float MQ135_CURVA_A = 102.2f;
const float MQ135_CURVA_B = -2.473f;
const uint32_t MQ135_ESPERA_INICIO_MS = 2UL * 60UL * 1000UL;

// ============================================
// UMBRALES POR FASE DE COMPOSTAJE
// 0 = MESOFILICA, 1 = TERMOFILICA, 2 = MADURACION
// ============================================
const uint8_t FASE_ACTUAL = 0;

struct UmbralesFase {
  const char *nombre;
  float humedadMin;
  float humedadMax;
  float nh3Min;
  float nh3Max;
};

const UmbralesFase UMBRALES_FASE[] = {
  {"MESOFILICA",  55.0f, 65.0f, 12.0f,  20.0f},
  {"TERMOFILICA", 45.0f, 65.0f, 50.0f, 500.0f},
  {"MADURACION",  25.0f, 50.0f, 10.0f,  15.0f}
};
static_assert(FASE_ACTUAL < 3, "FASE_ACTUAL debe ser 0, 1 o 2");

const char *evaluarGasPorFase(float ppm, bool disponible) {
  if (!disponible || !isfinite(ppm)) return "SIN LECTURA";
  const float minimo = UMBRALES_FASE[FASE_ACTUAL].nh3Min;
  const float maximo = UMBRALES_FASE[FASE_ACTUAL].nh3Max;
  if (ppm < minimo) return "BAJO";
  if (ppm > maximo) return "ALTO";
  return "EN RANGO";
}

const char *evaluarHumedadPorFase(float humedadPct) {
  if (!isfinite(humedadPct)) return "SIN LECTURA";
  const float minimo = UMBRALES_FASE[FASE_ACTUAL].humedadMin;
  const float maximo = UMBRALES_FASE[FASE_ACTUAL].humedadMax;
  if (humedadPct < minimo) return "BAJA";
  if (humedadPct > maximo) return "ALTA";
  return "EN RANGO";
}

struct LecturaMQ135 {
  float aoV;
  float rsKohm;
  float r0Kohm;
  float nh3Ppm;
  const char *estado;
  bool valida;
};

// Declaracion explicita para el preprocesador de Arduino.
LecturaMQ135 leerMQ135(int adc, int mv, uint32_t transcurrido);

float cargaEfectivaMQ135() {
  return (MQ135_RL_KOHM * (MQ135_DIV_SUP_KOHM + MQ135_DIV_INF_KOHM)) /
         (MQ135_RL_KOHM + MQ135_DIV_SUP_KOHM + MQ135_DIV_INF_KOHM);
}

float resistenciaMQ135(float vc, float ao, float rl) {
  return rl * (vc / ao - 1.0f);
}

LecturaMQ135 leerMQ135(int adc, int mv, uint32_t transcurrido) {
  LecturaMQ135 l = {NAN, NAN, NAN, NAN, "SIN LECTURA", false};

  if (adc >= 4090) {
    l.estado = "ADC SATURADO";
    return l;
  }
  if (mv < 150 || mv > 3100) {
    l.estado = "mV FUERA RANGO";
    return l;
  }

  float ao = (mv / 1000.0f) *
             (MQ135_DIV_SUP_KOHM + MQ135_DIV_INF_KOHM) / MQ135_DIV_INF_KOHM;
  if (ao <= 0.0f || ao >= MQ135_VC_V) {
    l.estado = "AO INVALIDA";
    return l;
  }

  float rl = cargaEfectivaMQ135();
  l.aoV = ao;
  l.rsKohm = resistenciaMQ135(MQ135_VC_V, ao, rl);
  l.r0Kohm = resistenciaMQ135(MQ135_VC_V, MQ135_AO_REFERENCIA_V, rl) /
             MQ135_RATIO_AIRE;

  if (transcurrido < MQ135_ESPERA_INICIO_MS) {
    l.estado = "CALENTANDO";
    return l;
  }

  float ppm = MQ135_CURVA_A * powf(l.rsKohm / l.r0Kohm, MQ135_CURVA_B);
  if (!isfinite(ppm) || ppm <= 0.0f) {
    l.estado = "ERROR CALCULO";
    return l;
  }
  if (ppm < 10.0f || ppm > 1000.0f) {
    l.estado = "FUERA RANGO";
    return l;
  }

  l.nh3Ppm = ppm;
  l.estado = "OK";
  l.valida = true;
  return l;
}

// OBJETOS
Adafruit_SH1106G pantalla(128, 64, &Wire, -1);

OneWire oneWire(DS18B20_PIN);
DallasTemperature sensorTemp(&oneWire);

// VARIABLES
unsigned long ultimaLectura = 0;
bool ventiladoresEncendidos = false;
bool oledDisponible = false;

// Control automatico de ventilacion por umbral superior de NH3
const float FAN_FACTOR_APAGADO = 0.80f;
const uint8_t FAN_LECTURAS_CONFIRMACION = 3;
uint8_t lecturasGasAlto = 0;
uint8_t lecturasGasBajo = 0;

bool gasAltoParaVentilar(float ppm, float limite) {
  return isfinite(ppm) && ppm >= limite;
}

bool gasBajoParaDetener(float ppm, float limite) {
  return isfinite(ppm) && ppm <= limite * FAN_FACTOR_APAGADO;
}

void controlarVentilacion(float ppm, bool disponible) {
  if (!disponible || !isfinite(ppm)) {
    lecturasGasAlto = 0;
    lecturasGasBajo = 0;
    return;
  }

  const float limite = UMBRALES_FASE[FASE_ACTUAL].nh3Max;
  bool siguiente = ventiladoresEncendidos;

  if (!ventiladoresEncendidos) {
    lecturasGasBajo = 0;
    lecturasGasAlto = gasAltoParaVentilar(ppm, limite) ? lecturasGasAlto + 1 : 0;
    if (lecturasGasAlto >= FAN_LECTURAS_CONFIRMACION) siguiente = true;
  } else {
    lecturasGasAlto = 0;
    lecturasGasBajo = gasBajoParaDetener(ppm, limite) ? lecturasGasBajo + 1 : 0;
    if (lecturasGasBajo >= FAN_LECTURAS_CONFIRMACION) siguiente = false;
  }

  if (siguiente != ventiladoresEncendidos) {
    ventiladoresEncendidos = siguiente;
    lecturasGasAlto = 0;
    lecturasGasBajo = 0;
    digitalWrite(VENTILADOR_1, siguiente ? HIGH : LOW);
    digitalWrite(VENTILADOR_2, siguiente ? HIGH : LOW);
    Serial.println(siguiente ? "VENTILADORES: ENCENDIDOS (NH3 alto)" :
                               "VENTILADORES: APAGADOS (NH3 en rango)");
  }
}

// ============================================
// VARIABLES FIREBASE
// ============================================

struct LecturaRed {
  float temperatura;
  int humedad1, humedad2, gas;
  float nh3Ppm;
  bool nh3Valido;
  bool cerrado, valida;
  int64_t timestamp;
};

QueueHandle_t colaRed;

String token;
uint32_t loginEn = 0;
String ultimoCiclo;
uint32_t ultimoHistorico = 0;
bool hayHistorico = false;

// ============================================
// SOLICITUD HTTP
// ============================================

int solicitud(
  const String &url,
  const char *metodo,
  const String &body,
  String &respuesta
) {
  WiFiClientSecure cliente;

  cliente.setCACert(GOOGLE_ROOTS);
  cliente.setHandshakeTimeout(10);

  HTTPClient http;

  http.setConnectTimeout(8000);
  http.setTimeout(8000);

  if (!http.begin(cliente, url)) {
    return -1;
  }

  http.addHeader("Content-Type", "application/json");

  int code = http.sendRequest(metodo, body);

  respuesta = code > 0 ? http.getString() : "";

  http.end();

  return code;
}

// ============================================
// AUTENTICACION FIREBASE
// ============================================

bool autenticar() {
  JsonDocument credenciales;

  credenciales["email"] = DEVICE_EMAIL;
  credenciales["password"] = DEVICE_PASSWORD;
  credenciales["returnSecureToken"] = true;

  String body, respuesta;
  serializeJson(credenciales, body);

  int code = solicitud(
    String("https://identitytoolkit.googleapis.com/v1/accounts:signInWithPassword?key=") +
    FIREBASE_API_KEY,
    "POST",
    body,
    respuesta
  );

  JsonDocument doc;

  if (code != 200 || deserializeJson(doc, respuesta)) {
    Serial.printf("Firebase: acceso fallido (HTTP %d).\n", code);
    return false;
  }

  if (
    !doc["localId"].is<const char *>() ||
    doc["localId"].as<String>() != EXPECTED_UID
  ) {
    Serial.println("Firebase: UID incorrecto.");
    return false;
  }

  token = doc["idToken"].as<String>();
  loginEn = millis();

  return token.length() > 0;
}

// ============================================
// CALIBRACION DE HUMEDAD
// ============================================

bool calibracionValida() {
  return HUMEDAD_CALIBRADA &&
         FLOTADOR_VERIFICADO &&
         HUM1_SECO >= 0 &&
         HUM1_SECO <= 4095 &&
         HUM1_HUMEDO >= 0 &&
         HUM1_HUMEDO <= 4095 &&
         HUM2_SECO >= 0 &&
         HUM2_SECO <= 4095 &&
         HUM2_HUMEDO >= 0 &&
         HUM2_HUMEDO <= 4095 &&
         abs(HUM1_SECO - HUM1_HUMEDO) >= 100 &&
         abs(HUM2_SECO - HUM2_HUMEDO) >= 100;
}

float humedadPct(int raw, int seco, int humedo) {
  return constrain(
    100.0f * (raw - seco) / (humedo - seco),
    0.0f,
    100.0f
  );
}

bool cicloValido(const String &id) {
  if (id.isEmpty() || id.length() > 80) {
    return false;
  }

  for (size_t i = 0; i < id.length(); i++) {
    char c = id[i];
    if (!(
      (c >= 'a' && c <= 'z') ||
      (c >= 'A' && c <= 'Z') ||
      (c >= '0' && c <= '9') ||
      c == '_' ||
      c == '-'
    )) {
      return false;
    }
  }

  return true;
}

// ============================================
// TAREA FIREBASE
// ============================================

void tareaFirebase(void *) {
  WiFi.mode(WIFI_STA);
  WiFi.setAutoReconnect(true);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  configTime(0, 0, "pool.ntp.org", "time.google.com");

  for (;;) {
    if (WiFi.status() != WL_CONNECTED) {
      Serial.println("WiFi: esperando conexion...");
      WiFi.reconnect();

    } else if (time(nullptr) < 1700000000) {
      Serial.println("Esperando sincronizacion NTP...");

    } else if (!calibracionValida()) {
      Serial.println("Calibrar humedad y flotador.");

    } else if (
      (token.isEmpty() || uint32_t(millis() - loginEn) >= 3000000) &&
      !autenticar()
    ) {
      token = "";

    } else {
      String respuesta;
      String base = String(DATABASE_URL) + "/devices/" + DEVICE_ID;

      int code = solicitud(
        base + "/activeCycleId.json?auth=" + token,
        "GET",
        "",
        respuesta
      );

      JsonDocument doc;

      if (
        code == 200 &&
        !deserializeJson(doc, respuesta) &&
        doc.is<const char *>() &&
        cicloValido(doc.as<String>())
      ) {
        String ciclo = doc.as<String>();

        if (ciclo != ultimoCiclo) {
          ultimoCiclo = ciclo;
          hayHistorico = false;
        }

        LecturaRed l;

        if (
          xQueuePeek(colaRed, &l, 0) == pdTRUE &&
          l.valida &&
          l.timestamp > 0
        ) {
          struct timeval tv;
          gettimeofday(&tv, nullptr);

          int64_t edad =
            int64_t(tv.tv_sec) * 1000 +
            tv.tv_usec / 1000 -
            l.timestamp;

          if (edad >= 0 && edad < 10000) {
            JsonDocument update;
            auto latest = update["latest"].to<JsonObject>();

            latest["temperatureC"] = l.temperatura;
            latest["humidity1Pct"] = humedadPct(l.humedad1, HUM1_SECO, HUM1_HUMEDO);
            latest["humidity2Pct"] = humedadPct(l.humedad2, HUM2_SECO, HUM2_HUMEDO);
            latest["gasRaw"] = l.gas;

            if (l.nh3Valido && isfinite(l.nh3Ppm)) {
              latest["nh3Ppm"] = l.nh3Ppm;
            }

            latest["leachateFull"] = FLOTADOR_LLENO_EN_LOW ? l.cerrado : !l.cerrado;
            latest["timestamp"] = l.timestamp;

            bool guardar =
              !hayHistorico ||
              uint32_t(millis() - ultimoHistorico) >= 60000;

            if (guardar) {
              char id[64];
              snprintf(
                id,
                sizeof(id),
                "%lld_%08lx",
                (long long)l.timestamp,
                (unsigned long)esp_random()
              );
              update[String("readings/") + id].set(latest);
            }

            String payload;
            serializeJson(update, payload);

            code = solicitud(
              base + "/cycles/" + ciclo + ".json?auth=" + token,
              "PATCH",
              payload,
              respuesta
            );

            if (code == 200) {
              if (guardar) {
                hayHistorico = true;
                ultimoHistorico = millis();
              }
              Serial.println(guardar ? "Firebase OK: actual + historial." : "Firebase OK: actual.");
            } else {
              Serial.printf("Firebase: fallo HTTP %d.\n", code);
            }
          }
        } else {
          Serial.println("Firebase: esperando temperatura valida.");
        }
      } else {
        Serial.printf("Firebase: error ciclo activo HTTP %d.\n", code);
      }

      if (code == 401) {
        token = "";
      }
    }

    vTaskDelay(pdMS_TO_TICKS(20000));
  }
}

// ============================================
// PANTALLA OLED
// ============================================

void actualizarOLED(
  float humMediaPct,
  float humInferiorPct,
  float nh3Ppm,
  const char *estadoMQ,
  float temperatura,
  bool temperaturaValida,
  bool p45Cerrado
) {
  if (!oledDisponible) {
    return;
  }

  pantalla.clearDisplay();
  pantalla.setTextSize(1);
  pantalla.setTextColor(SH110X_WHITE);
  pantalla.setCursor(0, 0);

  pantalla.print("COMPOSTECH ");
  pantalla.println(UMBRALES_FASE[FASE_ACTUAL].nombre);

  pantalla.print("HM:");
  pantalla.print(humMediaPct, 0);
  pantalla.print("% HI:");
  pantalla.print(humInferiorPct, 0);
  pantalla.println("%");

  pantalla.print("NH3:");
  if (isfinite(nh3Ppm)) {
    pantalla.print(nh3Ppm, 1);
    pantalla.println(" ppm");
  } else {
    pantalla.println(estadoMQ);
  }

  pantalla.print("Temp:");
  if (temperaturaValida) {
    pantalla.print(temperatura, 1);
    pantalla.println(" C");
  } else {
    pantalla.println("SIN SENSOR");
  }

  pantalla.print("P45:");
  pantalla.println(p45Cerrado ? "CERRADO" : "ABIERTO");

  pantalla.print("VENT:");
  pantalla.println(ventiladoresEncendidos ? "ENCENDIDOS" : "APAGADOS");

  pantalla.display();
}

// ============================================
// SETUP
// ============================================

void setup() {
  Serial.begin(115200);

  // SENSORES ANALOGICOS
  pinMode(HUMEDAD_MEDIA, INPUT);
  pinMode(HUMEDAD_INFERIOR, INPUT);
  pinMode(MQ135_PIN, INPUT);

  analogReadResolution(12);
  analogSetPinAttenuation(MQ135_PIN, ADC_11db);

  // FLOTADOR
  pinMode(P45_PIN, INPUT_PULLUP);

  // VENTILADORES
  pinMode(VENTILADOR_1, OUTPUT);
  pinMode(VENTILADOR_2, OUTPUT);
  digitalWrite(VENTILADOR_1, LOW);
  digitalWrite(VENTILADOR_2, LOW);

  // TEMPERATURA
  sensorTemp.begin();
  sensorTemp.setResolution(11);
  sensorTemp.setWaitForConversion(false);
  sensorTemp.requestTemperatures();

  // OLED
  Wire.begin(OLED_SDA, OLED_SCL);
  oledDisponible = pantalla.begin(OLED_DIR, true);

  if (oledDisponible) {
    pantalla.clearDisplay();
    pantalla.setTextSize(1);
    pantalla.setTextColor(SH110X_WHITE);
    pantalla.setCursor(0, 0);
    pantalla.println("COMPOSTECH");
    pantalla.println("INICIANDO...");
    pantalla.display();
  } else {
    Serial.println("OLED NO DETECTADA");
  }

  Serial.println("============================");
  Serial.println("        COMPOSTECH");
  Serial.println("     SISTEMA INTEGRADO");
  Serial.println("============================");

  // FIREBASE
  colaRed = xQueueCreate(1, sizeof(LecturaRed));

  if (
    colaRed == nullptr ||
    xTaskCreate(
      tareaFirebase,
      "Firebase",
      16384,
      nullptr,
      1,
      nullptr
    ) != pdPASS
  ) {
    Serial.println("ERROR: tarea Firebase.");
  }

  ultimaLectura = millis();
}

// ============================================
// LOOP
// ============================================

void loop() {
  unsigned long ahora = millis();

  if (ahora - ultimaLectura >= INTERVALO_LECTURA) {
    ultimaLectura = ahora;

    // HUMEDAD
    int humedad1Raw = analogRead(HUMEDAD_MEDIA);
    int humedad2Raw = analogRead(HUMEDAD_INFERIOR);
    float hum1Pct = humedadPct(humedad1Raw, HUM1_SECO, HUM1_HUMEDO);
    float hum2Pct = humedadPct(humedad2Raw, HUM2_SECO, HUM2_HUMEDO);

    // MQ135
    int gas = analogRead(MQ135_PIN);
    int voltajeGas = analogReadMilliVolts(MQ135_PIN);
    LecturaMQ135 lecturaMQ = leerMQ135(gas, voltajeGas, ahora);

    // CONTROL AUTOMATICO DE VENTILACION
    controlarVentilacion(lecturaMQ.nh3Ppm, lecturaMQ.valida);

    // FLOTADOR
    bool p45Cerrado = digitalRead(P45_PIN) == LOW;

    // TEMPERATURA
    float temperatura = sensorTemp.getTempCByIndex(0);
    bool temperaturaValida =
      temperatura != DEVICE_DISCONNECTED_C &&
      isfinite(temperatura) &&
      temperatura >= -20 &&
      temperatura <= 100;

    // ENVIAR LECTURA A FIREBASE
    struct timeval tv;
    gettimeofday(&tv, nullptr);

    LecturaRed lectura = {
      temperatura,
      humedad1Raw,
      humedad2Raw,
      gas,
      lecturaMQ.nh3Ppm,
      lecturaMQ.valida,
      p45Cerrado,
      temperaturaValida,
      tv.tv_sec >= 1700000000 ?
        int64_t(tv.tv_sec) * 1000 + tv.tv_usec / 1000 :
        0
    };

    if (colaRed != nullptr) {
      xQueueOverwrite(colaRed, &lectura);
    }

    sensorTemp.requestTemperatures();

    // MONITOR SERIAL
    const UmbralesFase &fase = UMBRALES_FASE[FASE_ACTUAL];

    Serial.println("----------------------------");
    Serial.print("Fase activa: ");
    Serial.println(fase.nombre);

    Serial.print("Humedad media: ");
    Serial.print(hum1Pct, 1);
    Serial.print("% [");
    Serial.print(fase.humedadMin, 0);
    Serial.print("-");
    Serial.print(fase.humedadMax, 0);
    Serial.print("%] -> ");
    Serial.println(evaluarHumedadPorFase(hum1Pct));

    Serial.print("Humedad inferior: ");
    Serial.print(hum2Pct, 1);
    Serial.print("% [");
    Serial.print(fase.humedadMin, 0);
    Serial.print("-");
    Serial.print(fase.humedadMax, 0);
    Serial.print("%] -> ");
    Serial.println(evaluarHumedadPorFase(hum2Pct));

    Serial.print("MQ135 NH3: ");
    if (lecturaMQ.valida) {
      Serial.print(lecturaMQ.nh3Ppm, 2);
      Serial.print(" ppm [");
      Serial.print(fase.nh3Min, 0);
      Serial.print("-");
      Serial.print(fase.nh3Max, 0);
      Serial.print(" ppm] -> ");
      Serial.println(evaluarGasPorFase(lecturaMQ.nh3Ppm, lecturaMQ.valida));
    } else {
      Serial.println(lecturaMQ.estado);
    }

    Serial.print("Ventilacion: ");
    Serial.println(ventiladoresEncendidos ? "ENCENDIDOS" : "APAGADOS");

    Serial.print("Temperatura: ");
    if (temperaturaValida) {
      Serial.print(temperatura, 2);
      Serial.println(" C");
    } else {
      Serial.println("SENSOR NO DETECTADO");
    }

    Serial.print("Flotador P45: ");
    Serial.println(p45Cerrado ? "CERRADO" : "ABIERTO");
    Serial.println("----------------------------");

    // ACTUALIZAR OLED
    actualizarOLED(
      hum1Pct,
      hum2Pct,
      lecturaMQ.nh3Ppm,
      lecturaMQ.estado,
      temperatura,
      temperaturaValida,
      p45Cerrado
    );
  }
}