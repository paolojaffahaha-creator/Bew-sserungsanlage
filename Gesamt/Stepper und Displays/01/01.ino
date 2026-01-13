#include <TM1637Display.h>
#include <Stepper.h>
#include <Wire.h>
NEW SKETCH

#include "Adafruit_HTU21DF.h"

#define SCHRITTE_UMDREHUNG 2048  // Standard für 28BYJ-48

NEW SKETCH

// Inputs
const int Trockensensor = A10;
const int Dreher_Dauer = A11;
const int Dreher_Soll = A12;
const int Dreher_Luftfeuchtigkeit = A13;

// Outputs
const int Pumpe = 12;


// Motor
const int AIN1 = 5; //Mit Displays aufpassen
const int AIN2 = 6;

//Knopf für Motor
const int KNOPF_FENSTER_ZU = 7; 

bool fenster_geschlossen = false;

//Inputs
//Luftfeutchtigkeitssensor
Adafruit_HTU21DF htu = Adafruit_HTU21DF(); // Sensor-Objekt erstellen

// Displays
#define CLK1 9
#define DIO1 8
TM1637Display Display_Boden_Aktuell(CLK1, DIO1);

#define CLK2 3
#define DIO2 2
TM1637Display Display_Boden_Soll(CLK2, DIO2);

#define CLK3 5
#define DIO3 4
TM1637Display Display_Pumpdauer(CLK3, DIO3);

#define CLK4 7
#define DIO4 6
TM1637Display Display_Luftfeuchtigkeit(CLK4, DIO4);

// Variablen
int Soll_roh = 0;
int Dauer_roh = 0;
int Feuchtigkeit_roh = 0;
int Aktuell_roh = 0;

int Luftfeuchtigkeit_Soll = 0;

const int Pumpdauer_minimum = 1000;
const int Pumpdauer_maximum = 8000;

// Dreher Sollwert
int Soll_Wert = 0;
float Soll_umrechnung = 0;

// Trockenheitswert
int Aktueller_Wert = 0;
float Aktuell_umrechnung = 0;

// Zähler & Zeitvariablen
int Zaehler = 0;
unsigned long backup_zeit = 0;
const long Wartezeit = 60000;  // 1 Minute Wartezeit
unsigned long Zwischenzeit = 0;
bool Pumpstart = false;

unsigned long PumpstartZeit = 0;

unsigned long Displaywartezeit = 0;
const int Displayrefreshzeit = 1000;



//Setup
void setup() {
  // Displays initialisieren
  Display_Boden_Aktuell.setBrightness(0x0f);
  Display_Boden_Soll.setBrightness(0x0f);
  Display_Pumpdauer.setBrightness(0x0f);
  Display_Luftfeuchtigkeit.setBrightness(0x0f);

  // Motor
  motor.setSpeed(10);

  // Pumpe als Output
  pinMode(Pumpe, OUTPUT);


    // Sensor initialisieren
  if (!htu.begin()) {
    Serial.println("Fehler: HTU21D nicht gefunden!");
    while (1);
  }
}


//Loop
void loop() {
  unsigned long aktuelle_zeit = millis();

  // Relevante Daten auslesen
  Soll_roh = analogRead(Dreher_Soll);
  Dauer_roh = analogRead(Dreher_Dauer);
  Feuchtigkeit_roh = analogRead(Dreher_Luftfeuchtigkeit);
  Aktuell_roh = analogRead(Trockensensor);

  // Berechnungen
  Soll_umrechnung = 100 - (float)Soll_roh / 10.23;
  Soll_Wert = (int)Soll_umrechnung;

  Aktuell_umrechnung = (float)Aktuell_roh / 10.23;
  Aktueller_Wert = 100 - (int)Aktuell_umrechnung;

  // Pumpdauer berechnen
  int Pumpdauer = map(Dauer_roh, 0, 1023, Pumpdauer_minimum, Pumpdauer_maximum);
  Pumpdauer = constrain(Pumpdauer, Pumpdauer_minimum, Pumpdauer_maximum);

  //Ziel Feuchtigkeit berechnen
  Luftfeuchtigkeit_Soll = 100 - (int)((float)Feuchtigkeit_roh/10.23);

  // Pumpensteuerung Part 1
  if (Soll_Wert > Aktueller_Wert && (aktuelle_zeit - Zwischenzeit) > Wartezeit) {
    Zaehler++;  // Zähler hochzählen
    if (Zaehler > 100 && Pumpstart == false) {
      Pumpstart = true;
      PumpstartZeit = millis();
      Zaehler = 0;  // Zähler zurücksetzen
      Zwischenzeit = millis();
    }
  } else {
    Zaehler = 0;  // Zähler zurücksetzen, wenn der Boden feucht genug ist
  }

  // Pumpe steuern Part 2
  if (Pumpstart == true) {
    if ((aktuelle_zeit - PumpstartZeit) < Pumpdauer) {
      digitalWrite(Pumpe, HIGH);
    } else {
      digitalWrite(Pumpe, LOW);
      Pumpstart = false;  // Pumpstart zurücksetzen
    }
  }

  //Luftfeuchtigkeitskontrolle
  float temp = htu.readTemperature();
  float Luftfeuchtigkeit = htu.readHumidity();

  if (Luftfeuchtigkeit > 80.0 && fenster_geschlossen == true){
    
  } else if(){

  }

    //Display Anzeigen
  if (aktuelle_zeit - Displaywartezeit > Displayrefreshzeit){
    Display_Boden_Aktuell.showNumberDec(Aktueller_Wert);
    Display_Boden_Soll.showNumberDec(Soll_Wert);
    Display_Pumpdauer.showNumberDec(Pumpdauer/100); //Zeit in 1/10 Sekunden
    Display_Luftfeuchtigkeit.showNumberDec((int)Luftfeuchtigkeit);
    Displaywartezeit = millis();
  }
}
                                        //Funktionen 
//Funktion um das Fenster zu stoppen
void fenster_stoppen() {
  analogWrite(AIN1, 0);
  analogWrite(AIN2, 0);
}

//Funktion um das Fenster auf zu fahren
void fenster_oeffnen() {
  analogWrite(AIN1, 150);
  analogWrite(AIN2, 0);
}

//Funktion um das Fenster auf zu fahren
void fenster_schliessen() {
  analogWrite(AIN1, 0);
  analogWrite(AIN2, 150);
}