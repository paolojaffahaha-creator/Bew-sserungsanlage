#include <TM1637Display.h>

// Display für die Anzeige der Aktuellen Feuchtigkeit
#define CLK1 9
#define DIO1 8
TM1637Display display1(CLK1, DIO1);

// Display für die Anzeige des Sensorwerts
#define CLK2 3
#define DIO2 2
TM1637Display display2(CLK2, DIO2);

// Display für die Anzeige der Pumpdauer
#define CLK3 5
#define DIO3 4
TM1637Display display3(CLK3, DIO3);

// Display für die Anzeige der Pumpdauer
#define CLK4 7
#define DIO4 6
TM1637Display display4(CLK4, DIO4);


void setup() {
  display1.setBrightness(0x0f);
  display2.setBrightness(0x0f);
  display3.setBrightness(0x0f);
  display4.setBrightness(0x0f);
}

void loop() {
  // Beispielanzeige
  display1.showNumberDec(1234);
  display2.showNumberDec(5678);
  display3.showNumberDec(9101);
  display4.showNumberDec(1122);
  delay(1000);
}
