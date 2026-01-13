#include "SensorManager.h"

// Konstruktor
SensorManager::SensorManager(int pinP1, int pinP2, int pinP3) {
  // Wir müssen keine DHT Pins mehr speichern.
  // Der GY-21 wird später in init() automatisch auf dem I2C Bus gesucht.
  
  _soilPins[0] = pinP1; 
  _soilPins[1] = pinP2; 
  _soilPins[2] = pinP3; 
}

void SensorManager::init() {
  // Bodensensoren als Input
  for (int i = 0; i < 3; i++) {
    pinMode(_soilPins[i], INPUT);
  }

  // GY-21 starten
  if (!_htu.begin()) {
    Serial.println("Fehler: GY-21 Sensor nicht gefunden!");
    // Falls er nicht geht, läuft das Programm trotzdem weiter,
    // liefert aber 0.0 zurück.
  }
}

SensorManager::SensorData SensorManager::lesen() {
  SensorData daten;

  // 1. Luftwerte lesen (GY-21)
  daten.luftTemp = _htu.readTemperature();
  daten.luftFeuchte = _htu.readHumidity();
  
  // Der GY-21 ist sehr schnell, wir brauchen hier keine extra Pause.

  // 2. Bodenwerte lesen
  for (int i = 0; i < 3; i++) {
    int rawValue = analogRead(_soilPins[i]);
    
    // Umrechnen: map(Wert, vonTrocken, vonNass, 0%, 100%)
    int prozent = map(rawValue, _trockenWert, _nassWert, 0, 100);

    // Begrenzen
    if (prozent < 0) prozent = 0;
    if (prozent > 100) prozent = 100;

    daten.bodenFeuchte[i] = prozent;
  }

  return daten;
}