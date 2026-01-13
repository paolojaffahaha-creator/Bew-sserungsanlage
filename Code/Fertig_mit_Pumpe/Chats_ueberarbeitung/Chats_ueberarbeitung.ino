// Bibliotheken
#include <TM1637Display.h>

// Inputs
const int Pumpe = 12;
const int Knopf = 34;
const int Bodensensor = A0;
const int Maximum_Dreher = A1;
const int Pumpdauer_Dreher = A2;

// Display für die Anzeige der Aktuellen Feuchtigkeit
#define CLK1 9
#define DIO1 8
TM1637Display display1(CLK1, DIO1);

// Display für die Anzeige des Sensorwerts
#define CLK2 11
#define DIO2 10
TM1637Display display2(CLK2, DIO2);

// Display für die Anzeige der Pumpdauer
#define CLK3 6
#define DIO3 7
TM1637Display display3(CLK3, DIO3);

// Variablen für die Einstellung
int Maximalwert = 340;
float Umrechner = 0;
float Prozentual = 0;
int Read = 0;
int Pumpdauer = 2000;

// Durchgangszähler
int Durchgange = 0;

// Timer-Variablen für millis()
unsigned long pumpStartzeit = 0;
unsigned long warteStartzeit = 0;
bool pumpeAktiv = false;
bool warteModus = false;
const unsigned long wartezeit = 600000;      // 5 Minuten (300000ms)
int MaximalePumpDauer = 6000;                // 6 Sekunden

void setup() {
  Serial.begin(9600);

  // In- und Outputs
  pinMode(Bodensensor, INPUT);
  pinMode(Pumpe, OUTPUT);
  pinMode(Knopf, INPUT);
  pinMode(Maximum_Dreher, INPUT);

  // Display Helligkeit setzen
  display1.setBrightness(0x0f);
  display2.setBrightness(0x0f);
  display3.setBrightness(0x0f);

  //Startzeit des Programms dokumentieren
  unsigned long Zeit = millis();
}

void loop() {
  // Zeit erfassen
  unsigned long aktuelleZeit = millis();

  // Einlesen vom Potentiometer
  Read = analogRead(Maximum_Dreher);
  Umrechner = (float)Read;
  Prozentual = Umrechner / 1023 * 500;
  Maximalwert = (int)Prozentual + 201;

  // Sensorwert auslesen
  int sensorWert = analogRead(Bodensensor);
  
  //Pumpdauer festsetzen
  float Pumpdauerdreher = analogRead(Pumpdauer_Dreher)/1023.0;          //Wert zwischen 0-1 für die Pumpdauer
  Pumpdauer = MaximalePumpDauer * Pumpdauerdreher;                    //Wert zwischen 0 und 6000 (0und 6 sek.)
  if (Pumpdauer < 500){                                                 //MinimalWert für die Pumpe
    Pumpdauer = 500;
  }


  // Aktuelle Feutigkeit, Maximalwert und Pumpdauer im Display
  display1.showNumberDec(Maximalwert);
  display2.showNumberDec(sensorWert);
  display3.showNumberDecEx(Pumpdauer / 100, 0b01000000, true);       //Wird als Sekunden angezeigt, weil ein Punkt daziwschen gesetzt wird


  // Statusmeldung in Serial Monitor
  Serial.print("Sensorwert: ");
  Serial.println(sensorWert);


  //Pumpe anmachen, wenn 5 mal sesnorWert > Maximalwert 
  if (sensorWert > Maximalwert && Durchgange > 5){                                //Hier wird sichergestellt, dass 5 mal der Wert überschritten wurde
    if (!pumpeAktiv && !warteModus) {                                         //Wenn Pumpe nicht an und nicht gewartet wird
      digitalWrite(Pumpe, HIGH);
      pumpStartzeit = aktuelleZeit;                                           // Startzeit speichern
      pumpeAktiv = true;                                                      // Pumpe ist aktiv
    }

    // Prüfen, ob Pumpzeit abgelaufen ist
    if (pumpeAktiv && (aktuelleZeit - pumpStartzeit >= Pumpdauer)) {
      digitalWrite(Pumpe, LOW);
      pumpeAktiv = false;                                                     // Pumpe deaktivieren
      warteStartzeit = aktuelleZeit;                                          // Wartezeit starten
      warteModus = true;
    }

    // Nach Pumpvorgang 5 Minuten Wartezeit einhalten (ohne Blockierung)
    if (warteModus && (aktuelleZeit - warteStartzeit >= wartezeit)) {
      warteModus = false;
      Durchgange = 0;                                                     // Wartezeit zurücksetzen
    }                                                                        //Counter wird zurückgesetzt   
  }
  else if (sensorWert > Maximalwert){
    Durchgange++;                                                           //Counnter wird erhöht, damit 5 mal gecheckt wird, ob die Pumpe wirklich anspringen soll
  }

  delay(1000);                                                                 // 1 Sekunde warten, um die Anzeige nicht zu oft zu aktualisieren
}
