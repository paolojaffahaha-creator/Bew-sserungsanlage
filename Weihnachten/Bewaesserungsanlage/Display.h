#pragma once
#include <Arduino.h>
#include <TM1637Display.h>
#include <Wire.h>
#include <RTClib.h> 
#include "Settings.h"

class Display {
  public:
    Display(int clk, int dio, int btnIst, int btnSoll, int btnEnter, int pinPoti, int ledPins[]);
    void init();
    void update(Einstellungen &settings, int bodenFeuchte[], int luftFeuchte);
    int getAktuelleStunde(); 

  private:
    TM1637Display _display;
    RTC_DS3231 _rtc;
    
    int _pinIstButton, _pinSollButton, _pinEnterButton, _pinPoti;
    int _ledPins[6]; 

    // Der normale Anzeige-Modus
    enum Modus {
       PFLANZE_1 = 0,
       PFLANZE_2 = 1,
       PFLANZE_3 = 2,
       LUFT      = 3,       
       LICHT_AN  = 4,
       LICHT_AUS = 5
    };

    // NEU: Der Modus für die Zeiteinstellung
    enum ZeitModus {
       ZEIT_AUS = 0,
       ZEIT_STUNDEN = 1,
       ZEIT_MINUTEN = 2
    };

    Modus _aktuell;
    ZeitModus _zeitModus; // NEU: Speichert, ob wir gerade die Uhr stellen

    bool _einstellModus;
    
    unsigned long _lastButtonPress; 
    
    // Variablen für den Bildschirmschoner
    unsigned long _lastInteraction; 
    const unsigned long _timeout = 120000; 
    bool _schlafModus;

    // NEU: Variablen für den Triple-Click (View Button)
    int _viewClickCount;
    unsigned long _lastViewClick;

    // NEU: Zwischenspeicher für die Zeit-Einstellung
    int _tempStunde;
    int _tempMinute;

    // Hilfsfunktionen
    void updateLeds();
    void manualtime(); // NEU: Interne Funktion zum Starten der Zeiteinstellung
};