#pragma once
#include <Arduino.h>
#include <Wire.h>
#include "Adafruit_HTU21DF.h" // Bibliothek für GY-21

class SensorManager {
  public:
    struct SensorData {
      float luftTemp;
      float luftFeuchte;
      int bodenFeuchte[3]; // Array für 3 Pflanzen
    };

    // Konstruktor: Nur noch die 3 Pins für den Boden (Luft läuft über I2C)
    SensorManager(int pinPflanze1, int pinPflanze2, int pinPflanze3);

    void init();
    SensorData lesen();

  private:
    // Array für die Pins der 3 Bodensensoren
    int _soilPins[3]; 
    
    // Das Objekt für den GY-21 Sensor
    Adafruit_HTU21DF _htu;

    // --- KALIBRIERUNG BODEN ---
    // Hier deine Werte eintragen!
    const int _trockenWert = 600; 
    const int _nassWert = 280;    
};