#include <TM1637Display.h>

// Displays Pins
#define CLK1 9
#define DIO1 8
TM1637Display Display_1(CLK1, DIO1);

#define CLK2 3
#define DIO2 2
TM1637Display Display_2(CLK2, DIO2);

#define CLK3 5
#define DIO3 4
TM1637Display Display_3(CLK3, DIO3);

// Potentiometer Pins
const int Pot1 = A11;  // Potentiometer 1
const int Pot2 = A12;  // Potentiometer 2
const int Pot3 = A13;  // Potentiometer 3

void setup() {
  Serial.begin(9600);

  Display_1.setBrightness(0x0f);
  Display_2.setBrightness(0x0f);
  Display_3.setBrightness(0x0f);
}

void loop() {
  // Potentiometer-Werte auslesen
  int val1 = analogRead(Pot1);
  int val2 = analogRead(Pot2);
  int val3 = analogRead(Pot3);

  // Werte skalieren (0-1023 → 0-9999 für Displays)
  int display_val1 = map(val1, 0, 1023, 0, 9999);
  int display_val2 = map(val2, 0, 1023, 0, 9999);
  int display_val3 = map(val3, 0, 1023, 0, 9999);

  // Werte auf Displays ausgeben
  Display_1.showNumberDec(display_val1/100);
  Display_2.showNumberDec(display_val2/100);
  Display_3.showNumberDec(display_val3/100);

  // Serielle Ausgabe zur Überprüfung
  Serial.print("Pot1: ");
  Serial.print(val1);
  Serial.print(" | Pot2: ");
  Serial.print(val2);
  Serial.print(" | Pot3: ");
  Serial.println(val3);

  delay(200);
}
