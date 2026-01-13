#include <TM1637Display.h>
#include <Wire.h>

// Potentiometer Pins
const int PotPins[] = { A11, A12, A13 };

// Displays Pins
#define CLK1 23
#define DIO1 24
#define CLK2 25
#define DIO2 26
#define CLK3 27
#define DIO3 28
#define CLK4 29
#define DIO4 30

TM1637Display Displays[] = { 
  TM1637Display(CLK1, DIO1), 
  TM1637Display(CLK2, DIO2), 
  TM1637Display(CLK3, DIO3), 
  TM1637Display(CLK4, DIO4) 
};

unsigned long DisplayZeit = 0;
const unsigned long Zwischenzeit = 1000;
unsigned long aktuelleZeit = 0;

void setup() {
  // Displays anstellen
  Serial.begin(9600);
  for (int i = 0; i < 4; i++) {
    Displays[i].setBrightness(0x0f);
  }

  // Potentiometer als Eingang setzen
  for (int i = 0; i < 3; i++) {
    pinMode(PotPins[i], INPUT);
  }
}

void loop() {
  aktuelleZeit = millis();
  
  if (aktuelleZeit - DisplayZeit > Zwischenzeit) {
    for (int i = 0; i < 3; i++) {  // i = 0 bis 2 (weil 3 Potentiometer)
      int Wert = map(analogRead(PotPins[i]), 0, 1023, 0, 100);
      Displays[i].showNumberDec(Wert);
      Serial.print("Wert:");
      Serial.println(Wert);
    }
    DisplayZeit = aktuelleZeit;
  }

  // Display 4 zeigt immer "1234"
  Displays[3].showNumberDec(1234);
}
