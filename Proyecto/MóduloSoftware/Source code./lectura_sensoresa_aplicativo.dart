// Compostech · Fragmento de lectura y validación de telemetría de Firebase.

class SensorData {
  final double temperaturaC; // °C
  final double humedadPct; // Índice de humedad del material (%).
  final double? nh3Ppm; // Estimación de amoníaco en partes por millón.
  final bool lixiviadosLleno; // Sensor flotador P45
  final DateTime timestamp;
  final double? humedad2Pct;

  const SensorData({
    required this.temperaturaC,
    required this.humedadPct,
    this.nh3Ppm,
    required this.lixiviadosLleno,
    required this.timestamp,
    this.humedad2Pct,
  });

  /// Lee el campo opcional de NH₃ publicado en ppm por el dispositivo.
  factory SensorData.fromRealtime(Object? value) {
    if (value is! Map) throw const FormatException('Lectura inválida');
    double number(String key, double min, double max) {
      final n = value[key];
      if (n is! num || !n.isFinite || n < min || n > max) {
        throw FormatException('Campo inválido: $key');
      }
      return n.toDouble();
    }

    final timestamp = number('timestamp', 1, 8640000000000000);
    final full = value['leachateFull'];
    if (full is! bool || timestamp != timestamp.truncateToDouble()) {
      throw const FormatException('Fecha o lixiviados inválidos');
    }
    final ppm = value['nh3Ppm'];
    return SensorData(
      temperaturaC: number('temperatureC', -20, 100),
      humedadPct: number('humidity1Pct', 0, 100),
      humedad2Pct: number('humidity2Pct', 0, 100),
      nh3Ppm: ppm is num && ppm.isFinite && ppm >= 0 ? ppm.toDouble() : null,
      lixiviadosLleno: full,
      timestamp: DateTime.fromMillisecondsSinceEpoch(timestamp.toInt()),
    );
  }

  String get etiquetaNh3 {
    final ppm = nh3Ppm;
    if (ppm == null) return 'Lectura de NH₃ no disponible';
    return 'NH₃ estimado · ${ppm.toStringAsFixed(2).replaceAll('.', ',')} ppm';
  }
}
