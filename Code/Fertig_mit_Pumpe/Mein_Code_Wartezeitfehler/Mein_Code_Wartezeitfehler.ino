//Bibliotheken
#include <TM1637Display.h>

//Inputs
const int Pumpe = 12;
const int Knopf = 34;
const int Sensor = A0;

//Potentiometer für die Feuchtigkeit
const int Dreher = A1;

//Potentiometer für die Pumpdauer
int Pumpdauer = 2000;

//Display für die Anzeige der Feuchtigkeit
#define CLK1 9
#define DIO1 8
TM1637Display display1(CLK1, DIO1); //Display wird als Obejekt übernommen

//Display für die Anzeige der Pumpleistung
#define CLK2 11
#define DIO2 10
TM1637Display display2(CLK2, DIO2); //Display wird als Obejekt übernommen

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
  pinMode(Pumpe, OUTPUT);
  //Potentiometer Fechtigkeit
  pinMode(Dreher, INPUT);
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
  display2.showNumberDec(analogRead(Sensor));

  //Statusmeldung
  Serial.print("Aktuell: ");
  Serial.println(analogRead(Sensor));
  if (analogRead(Sensor)<200){
    Serial.println("Die Erde ist sehr nass!");
  } else if (analogRead(Sensor)>=200 && analogRead(Sensor) < Aktuell){
    Serial.println("Die Erde ist super!");
  } else {
    Serial.println("Die Erde ist sehr trocken!");
  }

  if (analogRead(Sensor) > Aktuell){
    digitalWrite(Pumpe, HIGH);
    delay(Pumpdauer);
    digitalWrite(Pumpe, LOW);
    delay(300000);
  }

  //Pumpe anmachen bei entsprechenden Werten 
  delay(1000);
}
