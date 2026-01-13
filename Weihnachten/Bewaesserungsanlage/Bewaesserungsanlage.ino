#include <Arduino.h>
#include <Wire.h>             // Für I2C (Uhr & Sensor)
#include <Servo.h>            // Für den Motor

// --- UNSERE EIGENEN DATEIEN EINBINDEN ---
#include "Settings.h"
#include "SensorManager.h"
#include "Display.h"
#include "WasserMarsch.h"

// ============================================================
// KONFIGURATION & PINS
// ============================================================

// --- SENSOREN (Boden) ---
#define PIN_BODEN_1 A0  // Pflanze Links
#define PIN_BODEN_2 A1  // Pflanze Mitte
#define PIN_BODEN_3 A2  // Pflanze Rechts

// --- UI (Display & Knöpfe) ---
#define PIN_CLK    39
#define PIN_DIO    38
#define PIN_VIEW   34   // Taster: Ansicht wechseln
#define PIN_EDIT   40   // Taster: Einstellmodus
#define PIN_ENTER  41   // Taster: Bestätigen
#define PIN_POTI   A9   // ACHTUNG: Auf A5 gelegt, damit A0-A2 frei sind!

// --- LED STATUS LEISTE (Reihenfolge: P1, P2, P3, Luft, An, Aus) ---
int ledPins[6] = {46,47,44,45,42,43};

// --- AKTORIK (Wasser & Luft & Licht) ---
#define PIN_SERVO  9
#define PIN_PUMPE  7
#define PIN_LICHT   3  // Relais für Pflanzenlicht

// --- ZUSTANDSAUTOMAT FÜR DAS GIESSEN ---
enum GiessStatus {
  IDLE,           // 0: Warten auf trockene Erde
  SERVO_FAEHRT,   // 1: Servo richtet sich aus
  PUMPT,          // 2: Wasser marsch
  COOLDOWN        // 3: Warten, bis Wasser versickert ist
};

GiessStatus aktuellerStatus = IDLE;   // Wir starten im Wartemodus
unsigned long giessTimer = 0;         // Merkt sich die Zeit (für millis)
int aktuellePflanzeIndex = -1;        // Welche Pflanze ist gerade dran?

// ============================================================
// OBJEKTE ERSTELLEN
// ============================================================

// 1. Der Container für unsere Wunsch-Werte
Einstellungen meineWuensche; 

// 2. Der Manager für das Display
Display hud(PIN_CLK, PIN_DIO, PIN_VIEW, PIN_EDIT, PIN_ENTER, PIN_POTI, ledPins);

// 3. Der Manager für die Sensoren (Nimmt nur Boden-Pins, Luft geht über I2C)
SensorManager sensoren(PIN_BODEN_1, PIN_BODEN_2, PIN_BODEN_3);

// 4. Der Manager für Servo und Wasser
WasserMarsch aktorik(PIN_SERVO, PIN_PUMPE);

// ============================================================
// SETUP
// ============================================================
void setup() {
  Serial.begin(9600);
  Serial.println("System startet...");

  // Alle Module initialisieren
  hud.init();
  sensoren.init();
  aktorik.init();
  aktorik.servoPositionieren(WasserMarsch::MITTE);

  pinMode(PIN_LICHT, OUTPUT);
  
  // Sicherstellen, dass alles aus ist
  digitalWrite(PIN_LICHT, LOW);
  digitalWrite(PIN_PUMPE, LOW);

  Serial.println("System bereit!");
}

// ============================================================
// LOOP
// ============================================================
void loop() {
  // 1. Daten holen
  SensorManager::SensorData daten = sensoren.lesen();
  unsigned long jetzt = millis(); // Aktuelle Zeit merken

  // 2. HUD bedienen (Das läuft jetzt IMMER flüssig!)
  hud.update(meineWuensche, daten.bodenFeuchte, daten.luftFeuchte);
}

