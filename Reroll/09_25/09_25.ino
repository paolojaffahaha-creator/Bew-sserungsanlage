#include <TM1637Display.h>
#include <Wire.h>
#include "Adafruit_HTU21DF.h"

// --- Sensor ---
Adafruit_HTU21DF htu;

// --- Eingaben ---
const int Button1 = 53;        // TTP223 #1
const int Button2 = 52;        // TTP223 #2
const int Potentiometer = A0;  // analog

int Anzeige = 0;
int Pot_Wert = 0;

// --- Zeitsteuerung für Potentiometer ---
unsigned long Zeit_aktuell = 0;
unsigned long Zeit_letztes_mal = 0;
unsigned long Zeit_delay = 500;

// --- TM1637-Displays ---
#define CLK1 31
#define DIO1 30
TM1637Display display1(CLK1, DIO1);   // Anzeige Counter

#define CLK2 33
#define DIO2 32
TM1637Display display2(CLK2, DIO2);   // Anzeige Poti

#define CLK3 35
#define DIO3 34
TM1637Display display3(CLK3, DIO3);   // Anzeige Temperatur

#define CLK4 37
#define DIO4 36
TM1637Display display4(CLK4, DIO4);   // Anzeige Feuchte

// --- Punkt zwischen Ziffer 2 und 3 ---
const uint8_t MID_DOT = 0x40;  // „colon“-LED beim TM1637

// --- Touchbutton-Status (für Flankenerkennung) ---
bool lastB1 = LOW, lastB2 = LOW;

// ---------- Hilfsfunktionen ----------

// float -> "XX.XX" mit Punkt in der Mitte
void showMidDot2(TM1637Display &disp, float value) {
  long v = (long)(value * 100.0 + (value >= 0 ? 0.5 : -0.5)); // runden auf 2 Nachkommastellen
  if (v < 0)    v = 0;     // keine negativen Werte anzeigen
  if (v > 9999) v = 9999;  // Obergrenze
  disp.showNumberDecEx((int)v, MID_DOT, false, 4, 0);
}

// int -> 4 Stellen ohne Punkt
void showInt4(TM1637Display &disp, int value) {
  if (value < 0)    value = 0;
  if (value > 9999) value = 9999;
  disp.showNumberDec(value, false, 4, 0);
}

// Sensorwerte auf Display3/4
void updateSensorDisplays(float temp, float hum) {
  showMidDot2(display3, temp);      // Temperatur als XX.XX
  showMidDot2(display4, hum);       // Feuchte als XX.XX
  // Alternative: ganze Prozent
  // showInt4(display4, (int)(hum + 0.5));
}

// Poti einlesen + auf Display2 zeigen
void Potentiometer_auslesen() {
  Pot_Wert = analogRead(Potentiometer);
  showInt4(display3, Pot_Wert);
}

// Touchbuttons auswerten (TTP223: active-HIGH, momentary)
void handleTouchButtons() {
  bool b1 = digitalRead(Button1);
  bool b2 = digitalRead(Button2);

  // Rising Edge = neu gedrückt
  if (b1 && !lastB1) {
    Anzeige++;
    showInt4(display1, Anzeige);
  }
  if (b2 && !lastB2) {
    Anzeige++;
    showInt4(display1, Anzeige);
  }

  lastB1 = b1;
  lastB2 = b2;
}

void setup() {
  Serial.begin(9600);

  pinMode(Button1, INPUT);  // TTP223 → kein Pullup nötig
  pinMode(Button2, INPUT);

  display1.setBrightness(0x0f);
  display2.setBrightness(0x0f);
  display3.setBrightness(0x0f);
  display4.setBrightness(0x0f);

  showInt4(display1, 0);
  showInt4(display2, 0);
  showInt4(display3, 0);
  showInt4(display4, 0);


}

void loop() {
  handleTouchButtons();

  Zeit_aktuell = millis();
  if (Zeit_aktuell - Zeit_letztes_mal > Zeit_delay) {
    Zeit_letztes_mal = Zeit_aktuell;
    Potentiometer_auslesen();
  }

}
