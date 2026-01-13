#include <TM1637Display.h>
#include <Wire.h>
#include "Adafruit_HTU21DF.h"
#include <Servo.h>

// Servo-Objekt erstellen
Servo WasserServo;

#define SERVO_PIN 4

// --- TM1637-Displays ---
#define CLK1 31
#define DIO1 30
TM1637Display display1(CLK1, DIO1);   // oben rechts

#define CLK2 33
#define DIO2 32
TM1637Display display2(CLK2, DIO2);   // oben links

#define CLK3 35
#define DIO3 34
TM1637Display display3(CLK3, DIO3);   // Anzeige Temperatur

#define CLK4 37
#define DIO4 36
TM1637Display display4(CLK4, DIO4);   // Anzeige Feuchte


      //IN und Outputs
// --- Eingaben ---
const int Button1 = 53;        // TTP223 #1
const int Button2 = 52;        // TTP223 #2
const int Potentiometer_Pin = A0;  // analog
const int Pumpe = 3;


      //Variablen für später

//Positionen
int links = 5;
int mittel = 90;
int rechts = 175;


// --- Zeitsteuerung für Potentiometer ---
unsigned long Zeit_aktuell = 0;
unsigned long Zeit_letztes_mal = 0;
unsigned long Zeit_delay = 2000;


//Variablen für Anzeigen
int Anzeige = 0;

//Pumpe und Servo
int Entscheider = 1;
int Entscheider_alt = Entscheider;
bool Servo_Sperre = false;

enum PumpenStati {Pumpe_Aus, Pumpe_An, Pumpe_Starten, Pumpe_Wartet, Pumpe_Abklingen};
PumpenStati PumpenStatus = Pumpe_Aus;

const unsigned long Pumpe_Wartezeit  = 1000; // vorheriges delay(1000)
const unsigned long Pumpe_An_Dauer = 2000; // vorheriges delay(2000)
const unsigned long Pumpen_Abklingzeit = 2000; //Zeit die der Servo sich nach dem Pumpen nicht bewegt
unsigned long Pumpen_Zeit = 0; // Zeitstempel der millis aufnimmt

// --- Punkt zwischen Ziffer 2 und 3 ---
const uint8_t MID_DOT = 0x40;  // „colon“-LED beim TM1637

// --- Touchbutton-Status (für Flankenerkennung) ---
bool lastB1 = LOW, lastB2 = LOW;

//Potentiomter
  //Mittelwert
const int NUM_SAMPLES = 10;
int potiWerte[NUM_SAMPLES];   // Speicher für die letzten 10 Werte
int indexPoti = 0;            // zeigt auf die aktuelle Position
long summe = 0;               // Summe aller Werte
bool bufferGefuellt = false;  // zeigt an, ob schon 10 Werte eingelesen wurden


int pos = 0;
int Hysterese = 30;

// === NEU: Utility: map angle->us und Refresh-Steuerung ===
int letzteServoPosDeg = 90;
unsigned long lastServoRefresh = 0;
const unsigned long SERVO_REFRESH_MS = 40; // alle ~40 ms Puls „auffrischen“
const int SERVO_MIN_US = 1000; // ggf. 1100 testen, je nach Servo
const int SERVO_MAX_US = 2000; // ggf. 1900 testen

int degToUs(int deg){
  if (deg < 0) deg = 0;
  if (deg > 180) deg = 180;
  long us = SERVO_MIN_US + (long)(SERVO_MAX_US - SERVO_MIN_US) * deg / 180;
  return (int)us;
}


//Setup#################################################################


void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);

    // WICHTIG: attach mit expliziten Pulsgrenzen
  WasserServo.attach(SERVO_PIN, SERVO_MIN_US, SERVO_MAX_US);
  WasserServo.writeMicroseconds( degToUs(mittel) );
  letzteServoPosDeg = mittel;
  delay(50);

  pinMode(Button1, INPUT);  // TTP223 → kein Pullup nötig
  pinMode(Button2, INPUT);
  pinMode(Pumpe, OUTPUT);
  digitalWrite(Pumpe, LOW);

  display1.setBrightness(0x0f);
  display2.setBrightness(0x0f);
  display3.setBrightness(0x0f);
  display4.setBrightness(0x0f);

  OhneMittelpunkt(display1, 0);
  OhneMittelpunkt(display2, 0);

  Entscheider = Entscheider_alt;

  for (int i = 0; i < NUM_SAMPLES; i++) {
    int w = analogRead(Potentiometer_Pin);
    potiWerte[i] = w;
    summe += w;
  }
  bufferGefuellt = true;

}

//Loop ######################################################################
void loop() {

  // Displays NICHT in jedem Loop hart schreiben -> entlasten (optional)
  static unsigned long lastDisp = 0;
  unsigned long now = millis();

  int avg = mittlererPotiWert();
  Entscheider = Servo_Einstellung(avg); // belässt deine Anzeige (display3) im Code
  ServoAusrichten(Entscheider);

  // --- NEU: Servo-Puls auch während der Pumpenphase „auffrischen“ ---
  if (now - lastServoRefresh >= SERVO_REFRESH_MS){
    // selbst wenn Servo_Sperre==true: nur Refresh, keine Positionsänderung
    WasserServo.writeMicroseconds( degToUs(letzteServoPosDeg) );
    lastServoRefresh = now;
  }

  // --- optional: Displays nur alle 100 ms updaten, falls du an anderer Stelle updatest
  // if (now - lastDisp >= 100) {
  //   OhneMittelpunkt(display3, Entscheider); // falls du das hier machen willst
  //   lastDisp = now;
  // }

  if (Entscheider != Entscheider_alt && PumpenStatus == Pumpe_Aus){
    PumpenStatus = Pumpe_Starten;
    Entscheider_alt = Entscheider;
  }
  Pumpe_pumpt();
}


//////Funktionen##############################################################

void Pumpe_pumpt(){
  switch(PumpenStatus){
    case Pumpe_Aus:
      //nichts passiert
      break;
    case Pumpe_Starten:
      Pumpen_Zeit=millis();
      PumpenStatus = Pumpe_Wartet;
      Servo_Sperre = true;
      break;
    case Pumpe_Wartet:
      if(millis()-Pumpen_Zeit >= Pumpe_Wartezeit) {
        PumpenStatus = Pumpe_An;
        Pumpen_Zeit = millis();
        digitalWrite(Pumpe, HIGH);
      }
      break;
    case Pumpe_An:
      if (millis()-Pumpen_Zeit >= Pumpe_An_Dauer) {
        digitalWrite(Pumpe, LOW);
        PumpenStatus = Pumpe_Abklingen;
        Pumpen_Zeit = millis();
      }
      break;
    case Pumpe_Abklingen:
      if(millis()-Pumpen_Zeit >= Pumpen_Abklingzeit){
        Pumpen_Zeit = 0;
        Servo_Sperre = false;
        PumpenStatus = Pumpe_Aus;
      }
      break;
  }
}

int Servo_Einstellung(int potiAvg){
  static int state = 2; // Start in Mitte

  const int TH1 = 1024/3;        // ~341
  const int TH2 = (1024*2)/3;    // ~682
  const int HYST = Hysterese;    // 30

  switch(state){
    case 1: // links (oben im Code als "links" beschrieben)
      if (potiAvg < TH2 - HYST) state = 2;
      break;

    case 2: // mitte
      if (potiAvg > TH2 + HYST)      state = 1;
      else if (potiAvg < TH1 - HYST) state = 3;
      break;

    case 3: // rechts
      if (potiAvg > TH1 + HYST) state = 2;
      break;
  }

  // Anzeige (optional anpassen)
  OhneMittelpunkt(display3, state);
  return state;
}

// === Servobewegung jetzt IMMER als Mikrosekunden senden
void ServoMove(int posDeg){
  if (!Servo_Sperre){
    int us = degToUs(posDeg);
    WasserServo.writeMicroseconds(us);
    letzteServoPosDeg = posDeg;
  }
}

void ServoAusrichten(int modus){
    //Servo richtet sich aus
  switch(modus){
    case 1:
      ServoMove(links);
      break;    
    case 2:
      ServoMove(mittel);
      break;
    case 3:
      ServoMove(rechts);
      break;
  }
}

int mittlererPotiWert() {

  int neuerWert = analogRead(Potentiometer_Pin);
  // alten Wert aus der Summe abziehen
  summe -= potiWerte[indexPoti];

  // neuen Wert ins Array schreiben
  potiWerte[indexPoti] = neuerWert;

  // neuen Wert zur Summe addieren
  summe += neuerWert;

  // Index weiterschalten (Ringpuffer)
  indexPoti++;
  if (indexPoti >= NUM_SAMPLES) {
    indexPoti = 0;
    bufferGefuellt = true;
  }

  // Mittelwert berechnen
  if (bufferGefuellt) {
    return summe / NUM_SAMPLES;
  } else {
    // solange der Puffer noch nicht voll ist
    return summe / indexPoti;  
  }
}

// float -> "XX.XX" mit Punkt in der Mitte
void Mittelpunkt(TM1637Display &disp, float value) {
  long v = (long)(value * 100.0 + (value >= 0 ? 0.5 : -0.5)); // runden auf 2 Nachkommastellen
  if (v < 0)    v = 0;     // keine negativen Werte anzeigen
  if (v > 9999) v = 9999;  // Obergrenze
  disp.showNumberDecEx((int)v, MID_DOT, false, 4, 0);
}

// int -> 4 Stellen ohne Punkt
void OhneMittelpunkt(TM1637Display &disp, int value) {
  if (value < 0)    value = 0;
  if (value > 9999) value = 9999;
  disp.showNumberDec(value, false, 4, 0);
}

// Sensorwerte auf Display3/4
void updateSensorDisplays(float temp, float hum) {
  Mittelpunkt(display3, temp);      // Temperatur als XX.XX
  Mittelpunkt(display4, hum);       // Feuchte als XX.XX
  // Alternative: ganze Prozent
  // showInt4(display4, (int)(hum + 0.5));
}






