//Bibliotheken
#include <TM1637Display.h>

//Inputs
const int Pumpe = 22;
const int Knopf = 34;
const int Sensor = A0;

//Potentiometer für die Feuchtigkeit
const int Dreher = A1;

//Potentiometer für die Pumpdauer
const int Dreher2 = A2;
int Pumpdauer = 2000;
int Pumpdreher = 0;
float Pumpi = 0;
float Pumpdauersec =0;


//Display für die Anzeige der Feuchtigkeit
#define CLK 9
#define DIO 8
TM1637Display display1(CLK, DIO); //Display wird als Obejekt übernommen

//Display für die Anzeige der Pumpleistung
#define CLK 11
#define DIO 10
TM1637Display display2(CLK, DIO); //Display wird als Obejekt übernommen

//Variablen für die Einstellung
int Aktuell = 340;
float Umrechner = 0;
float Prozentual = 0;
int Read = 0;


void setup() {
  //Kommunikation
  Serial.begin(9600);

  // In und Outputs
  pinMode(Sensor, INPUT);
  pinMode(Pumpe, OUTPUT);
  pinMode(Knopf, INPUT);
  //Potentiometer Fechtigkeit
  pinMode(Dreher, INPUT);
  //Potentiometer Pumpdauer
  pinMode(Dreher2, INPUT);

  //Display1
  display1.setBrightness(0x0f);  // Helligkeit 0-7

  //Display2
  display2.setBrightness(0x0f);  // Helligkeit 0-7
}

void loop() {
  //Einlesen vom Pottentiometer
  Read = analogRead(Dreher); //Ziel ist es, dass der Wert zwischen 200 und 701 eingestellt werden kann
  Umrechner = (float)Read;
  Prozentual = Umrechner/1023 * 500;
  Aktuell = (int)Prozentual + 201;
  Serial.print("Aktuell: ");
  Serial.println(Aktuell);

  //Aktuell auf dem Display anzeigen
  display1.showNumberDec(Aktuell);

  //Dauer der Pumpe einstellen
  Pumpdreher = analogRead(Dreher2);
  Pumpi = (float)Pumpdreher/1023;
  Pumpi = 10000 * Pumpi;
  Pumpdauer = (int)Pumpi;
  Pumpdauersec = Pumpi /10;
  //Display die Zahl anzeigen lassen
  display2.showNumberDecEx((int)Pumpdauersec, 0b01000000, true);
 

  //Pumpe anmachen bei entsprechenden Werten
  if (analogRead(Sensor)<200){
    Serial.print("Sensorwert: ");
    Serial.println(analogRead(Sensor));
    Serial.println("Die Erde ist sehr nass!");
  } else if (analogRead(Sensor)>=200 && analogRead(Sensor) < Aktuell){
    Serial.print("Sensorwert: ");
    Serial.println(analogRead(Sensor));
    Serial.println("Die Erde ist super!");
  } else {
    Serial.print("Sensorwert: ");
    Serial.println(analogRead(Sensor));
    Serial.println("Die Erde ist sehr trocken!");
  } 
  delay(5000);
}
