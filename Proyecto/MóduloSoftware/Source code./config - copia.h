#pragma once

// RED WIFI DE 2,4 GHz
static const char WIFI_SSID[] = "HONOR";
static const char WIFI_PASSWORD[] = "alex200611";

// FIREBASE Y CUENTA DEL ESP32
static const char FIREBASE_API_KEY[] =
    "AIzaSyCimY1xIdpVFOGous0RH393NpwUANZV5Ag";

static const char DEVICE_EMAIL[] =
    "junioraliagacueva@gmail.com";

static const char DEVICE_PASSWORD[] =
    "yateolvidaste1";

static const char EXPECTED_UID[] =
    "5GUjL00fz2UdQ3UA7D9TOXvrMS03";

static const char DATABASE_URL[] =
    "https://compostec-e4cac-default-rtdb.firebaseio.com";

static const char DEVICE_ID[] = "compostera_001";

// ENVIO AL CICLO ACTIVO PARA MOSTRAR EN HOME
static const bool MODO_PRUEBAS = false;

// CALIBRACION DE HUMEDAD EN ADC
static const int HUM1_SECO = 2950;
static const int HUM1_HUMEDO = 1340;

static const int HUM2_SECO = 3125;
static const int HUM2_HUMEDO = 1657;

static const bool HUMEDAD_CALIBRADA = true;

// FLOTADOR VERIFICADO POR EL EQUIPO
static const bool FLOTADOR_VERIFICADO = true;

// Conservar si comprobaron que LOW corresponde a deposito lleno.
static const bool FLOTADOR_LLENO_EN_LOW = true;

// DESACTIVAR ALTERNANCIA DE PRUEBA DE VENTILADORES
// En el INO actual, false mantiene apagados los ventiladores.
static const bool PRUEBA_VENTILADORES = false;
