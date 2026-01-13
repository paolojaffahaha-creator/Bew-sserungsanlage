// Bibliotheken
#include <TM1637Display.h>

// Inputs
const int Pumpe = 12;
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
#define CLK3 7
#define DIO3 6
TM1637Display display3(CLK3, DIO3);

// Variablen für die Einstellung
int Maximalwert = 340;
int Read = 0;
int Pumpdauer = 2000;
int Durchgange = 0;


// Timer-Variablen für millis()
unsigned long pumpStartzeit = 0;
unsigned long warteStartzeit = 0;
bool pumpeAktiv = false;
bool warteModus = false;
const unsigned long wartezeit = 600000; // 10 Minuten (600000ms)
int MaximalePumpDauer = 6000;           // 6 Sekunden

void setup() {
    Serial.begin(9600);

    // In- und Outputs
    pinMode(Bodensensor, INPUT);
    pinMode(Pumpe, OUTPUT);
    pinMode(Maximum_Dreher, INPUT);
    pinMode(Pumpdauer_Dreher, INPUT);

    // Display Helligkeit setzen
    display1.setBrightness(0x0f);
    display2.setBrightness(0x0f);
    display3.setBrightness(0x0f);
}

void loop() {
    unsigned long aktuelleZeit = millis();

    // Potentiometerwerte einlesen
    Read = analogRead(Maximum_Dreher);
    Maximalwert = (Read / 1023.0 * 500) + 201;

    // Sensorwert auslesen
    int sensorWert = analogRead(Bodensensor);

    // Pumpdauer berechnen
    float Pumpdauerdreher = analogRead(Pumpdauer_Dreher) / 1023.0;
    Pumpdauer = (int)(MaximalePumpDauer * Pumpdauerdreher);

    // Mindest-Pumpdauer setzen (z. B. 500ms)
    if (Pumpdauer < 500) Pumpdauer = 500;
    Serial.println(Pumpdauer);

    // Statusmeldung der Displays
    static unsigned long letzteAnzeige = 0;
    if (aktuelleZeit - letzteAnzeige >= 1000) {
        letzteAnzeige = aktuelleZeit;
        display1.showNumberDec(Maximalwert);
        display3.showNumberDec(sensorWert);
        int anzeigeWert = (Pumpdauer / 100) * 10; // Hinten eine Null anhängen
        display2.showNumberDecEx(anzeigeWert, 0b01000000, false);
    }

    // Pumpe nur einschalten, wenn der Wert 5 Mal überschritten wurde
    if (sensorWert > Maximalwert && Durchgange > 5) {
        if (!pumpeAktiv && !warteModus) {
            digitalWrite(Pumpe, HIGH);
            pumpStartzeit = aktuelleZeit;
            pumpeAktiv = true;
        }

        // Prüfen, ob Pumpzeit abgelaufen ist
        if (pumpeAktiv && (aktuelleZeit - pumpStartzeit >= Pumpdauer)) {
            digitalWrite(Pumpe, LOW);
            pumpeAktiv = false;
            warteStartzeit = aktuelleZeit;
            warteModus = true;
        }

        // Wartezeit nach dem Pumpen einhalten
        if (warteModus && (aktuelleZeit - warteStartzeit >= wartezeit)) {
            warteModus = false;

            // Zähler erst nach Wartezeit zurücksetzen, wenn Pumpe aktiv war
            if (pumpeAktiv) {
                Durchgange = 0;
            }
        }
    }
    else if (sensorWert > Maximalwert) {
        Durchgange++; // Wert 5-mal überprüfen
    }
}
