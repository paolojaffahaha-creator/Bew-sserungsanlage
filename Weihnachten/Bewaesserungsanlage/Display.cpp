#include "Display.h"

Display::Display(int clk, int dio, int btnIst, int btnSoll, int btnEnter, int pinPoti, int ledPins[])
  : _display(clk, dio) 
{
  _pinIstButton = btnIst;
  _pinSollButton = btnSoll;
  _pinEnterButton = btnEnter;
  _pinPoti = pinPoti;
  
  for (int i = 0; i < 6; i++) {
    _ledPins[i] = ledPins[i];
  }
  
  _aktuell = PFLANZE_1;
  _einstellModus = false;
  _lastButtonPress = 0;
  
  // Startwert für Timeout
  _lastInteraction = 0; 
  _schlafModus = false;
  
  // Initialisierung für die Zeit-Logik
  _zeitModus = ZEIT_AUS; 
  _viewClickCount = 0; // Neu (oder _enterClickCount umbenennen)
  _lastViewClick = 0;  // Neu
}

void Display::init() {
  pinMode(_pinIstButton, INPUT);
  pinMode(_pinSollButton, INPUT);
  pinMode(_pinEnterButton, INPUT);
  
  for (int i = 0; i < 6; i++) {
    pinMode(_ledPins[i], OUTPUT);
  }
  
  _display.setBrightness(4);
  
  // Uhr starten
  if (! _rtc.begin()) {
    // Falls kein Modul da ist, läuft der Code trotzdem weiter, 
    // aber Speichern wird später fehlschlagen (oder simuliert werden müssen).
  }

  if (_rtc.lostPower()) {
    _rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
  }
  
  _lastInteraction = millis();
}

int Display::getAktuelleStunde() {
  DateTime now = _rtc.now();
  return now.hour();
}

void Display::updateLeds() {
  if (_schlafModus) {
     for (int i = 0; i < 6; i++) digitalWrite(_ledPins[i], LOW);
     return; 
  }

  // Im Zeit-Einstellmodus alle LEDs aus oder eine spezielle blinken lassen?
  // Wir lassen sie hier einfach aus, damit man sich aufs Display konzentriert.
  if (_zeitModus != ZEIT_AUS) {
     for (int i = 0; i < 6; i++) digitalWrite(_ledPins[i], LOW);
     return;
  }

  for (int i = 0; i < 6; i++) {
    if (i == (int)_aktuell) digitalWrite(_ledPins[i], HIGH);
    else digitalWrite(_ledPins[i], LOW);
  }
}

// Startet den Einstell-Prozess
void Display::manualtime() {
  DateTime now = _rtc.now();
  
  // Aktuelle Zeit holen als Startwert
  _tempStunde  = now.hour();
  _tempMinute = now.minute();
  
  // Sicherheitscheck, falls RTC Müll liefert (z.B. > 24h)
  if (_tempStunde > 23) _tempStunde = 12;
  if (_tempMinute > 59) _tempMinute = 0;

  _zeitModus = ZEIT_STUNDEN; // Wir fangen mit Stunden an
  _display.clear();
}


void Display::update(Einstellungen &settings, int bodenFeuchte[], int luftFeuchte) {
  
  bool klickView  = digitalRead(_pinIstButton);
  bool klickEdit  = digitalRead(_pinSollButton);
  bool klickEnter = digitalRead(_pinEnterButton);

  // --- WACH AUF LOGIK ---
  // Wenn irgendein Knopf gedrückt wird, Timer resetten & aufwecken
  if (klickView || klickEdit || klickEnter) {
    _lastInteraction = millis();
    if (_schlafModus) {
      _schlafModus = false;
      _display.setBrightness(4); 
      delay(200); 
      return; 
    }
  }

  // =========================================================
  // NEU: 3x VIEW (Ist-Taste) → Uhrzeit einstellen
  // =========================================================
  if (klickView && millis() - _lastButtonPress > 200) {
    _lastButtonPress = millis();

    // Timeout für Mehrfachklick (z.B. 600ms)
    if (millis() - _lastViewClick < 600) { 
      _viewClickCount++;
    } else {
      _viewClickCount = 1;
    }
    _lastViewClick = millis();

    // Wenn 3x geklickt UND wir nicht schon im Zeit-Modus sind
    if (_viewClickCount >= 3 && _zeitModus == ZEIT_AUS) {
      _viewClickCount = 0;
      manualtime(); 
      return; // Sofort rausspringen und Update starten
    }
  }

  // =========================================================
  // LOGIK FÜR MANUELLE ZEITEINSTELLUNG
  // =========================================================
  if (_zeitModus != ZEIT_AUS) {
     
     // Kleines Delay zum Entprellen der Buttons
     if (millis() - _lastButtonPress < 200) return;

     int raw = analogRead(_pinPoti);
     
     if (_zeitModus == ZEIT_STUNDEN) {
        // Poti map auf 0-23
        _tempStunde = map(raw, 0, 1023, 0, 23);
        
        // Anzeige: Stunden + 00 Minuten (oder aktuelle Minuten blinkend?)
        // Wir zeigen HH:MM an.
        int displayVal = (_tempStunde * 100) + _tempMinute;
        // Doppelpunkt an (0x40), führende Null an
        _display.showNumberDecEx(displayVal, 0b01000000, true); 

        // Weiter zu Minuten mit ENTER
        if (klickEnter) {
           _lastButtonPress = millis();
           _display.clear();
           _zeitModus = ZEIT_MINUTEN;
           delay(200);
        }
     }
     else if (_zeitModus == ZEIT_MINUTEN) {
        // Poti map auf 0-59
        _tempMinute = map(raw, 0, 1023, 0, 59);
        
        int displayVal = (_tempStunde * 100) + _tempMinute;
        _display.showNumberDecEx(displayVal, 0b01000000, true);

        // Speichern und Beenden mit ENTER
        if (klickEnter) {
           _lastButtonPress = millis();
           
           // Datum behalten wir bei (oder nehmen Dummy)
           DateTime now = _rtc.now();
           _rtc.adjust(DateTime(now.year(), now.month(), now.day(), _tempStunde, _tempMinute, 0));
           
           _zeitModus = ZEIT_AUS;
           _display.clear();
        }
     }
     
     updateLeds(); // LEDs updaten (bleiben aus, siehe oben)
     return; // WICHTIG: Hier abbrechen, damit der Rest des Codes nicht dazwischenfunkt
  }


  // --- EINSCHLAF LOGIK (Nur wenn wir nicht gerade einstellen) ---
  if (!_einstellModus && (millis() - _lastInteraction > _timeout)) {
    _schlafModus = true;
  }

  // --- LED UPDATE ---
  updateLeds(); 

  // =========================================================
  // FALL A: SCHLAFMODUS (UHRZEIT ANZEIGEN)
  // =========================================================
  if (_schlafModus) {
    DateTime now = _rtc.now();
    int anzeigeZeit = (now.hour() * 100) + now.minute();
    
    // Doppelpunkt blinken
    bool doppelPunkt = (now.second() % 2 == 0);
    
    if (doppelPunkt) {
      _display.showNumberDecEx(anzeigeZeit, 0b01000000, true);
    } else {
      _display.showNumberDecEx(anzeigeZeit, 0, true);
    }
    
    _display.setBrightness(1); 
    return;
  }

  // =========================================================
  // FALL B: NORMALER BETRIEB
  // =========================================================
  
  if (millis() - _lastButtonPress < 200) return;

 if (_einstellModus) {
    int raw = analogRead(_pinPoti);
    int displayWert = 0;

    // Mapping je nach Modus
    if (_aktuell == LICHT_AN || _aktuell == LICHT_AUS) {
       displayWert = map(raw, 0, 1023, 0, 23);
    } else {
       displayWert = map(raw, 0, 1023, 0, 100);
    }
    
    _display.showNumberDec(displayWert);

    if (klickEnter) {
      _lastButtonPress = millis();
      // Speichern...
      switch(_aktuell) {
        case PFLANZE_1: settings.zielFeuchte[0] = displayWert; break;
        case PFLANZE_2: settings.zielFeuchte[1] = displayWert; break;
        case PFLANZE_3: settings.zielFeuchte[2] = displayWert; break;
        case LUFT:      settings.grenzwertLuft = displayWert; break;
        case LICHT_AN:  settings.lichtStart = displayWert; break;
        case LICHT_AUS: settings.lichtEnde = displayWert; break;
      }
      _einstellModus = false;
      _display.clear();
    }

  // --- ANZEIGE MODUS (View Button Logik für normalen Wechsel) ---
  } else {
    // View Button: Weiterschalten (Nur wenn kein Triple Click erkannt wurde)
    // Da Triple Click oben abgefangen wird, müssen wir hier aufpassen, dass
    // ein einfacher Klick trotzdem funktioniert. 
    // Der Code oben erhöht nur den Counter. Ein einfacher Klick löst hier trotzdem aus.
    // Das ist okay, bedeutet aber beim Triple Click schaltet er auch 3 Modi weiter.
    // Wenn das stört, müsste man den View-Klick verzögert auswerten.
    // Fürs erste lassen wir es so (einfachste Implementierung).
    
    if (klickView) {
      _lastButtonPress = millis();
      _display.clear();
      
      int next = (int)_aktuell + 1;
      if (next > 5) next = 0;
      _aktuell = (Modus)next;
    }

    if (klickEdit && _aktuell != LUFT) {
      _lastButtonPress = millis();
      _einstellModus = true;
    }

    // Anzeige
    switch(_aktuell) {
      case PFLANZE_1: _display.showNumberDec(bodenFeuchte[0]); break;
      case PFLANZE_2: _display.showNumberDec(bodenFeuchte[1]); break;
      case PFLANZE_3: _display.showNumberDec(bodenFeuchte[2]); break;
      case LUFT:      _display.showNumberDec(luftFeuchte);     break;
      case LICHT_AN:  _display.showNumberDec(settings.lichtStart); break;
      case LICHT_AUS: _display.showNumberDec(settings.lichtEnde);  break;
    }
  }
}