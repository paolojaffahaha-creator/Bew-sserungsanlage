#include <Stepper.h>

// Schritte pro Umdrehung für den 28BYJ-48 (mit Getriebe)
// Das interne Getriebe hat eine Übersetzung von ca. 64:1
const int STEPS_PER_REV = 2048; 

// Pins am ULN2003 Modul: IN1, IN3, IN2, IN4 
// Achtung: Die Reihenfolge 1-3-2-4 ist bei diesem Motor oft nötig!
Stepper myStepper(STEPS_PER_REV, 8, 10, 9, 11);

void setup() {
  Serial.begin(9600);
  myStepper.setSpeed(10); // Geschwindigkeit in U/min (max ca. 15 bei 5V)
  Serial.println("Stepper bereit. Sende Schritte (z.B. 500 oder -500)");
}

void loop() {
  if (Serial.available() > 0) {
    long steps = Serial.parseInt();
    
    if (steps != 0) {
      Serial.print(steps);
      Serial.println(" Schritte werden ausgefuehrt...");
      
      myStepper.step(steps);
      
      Serial.println("Fertig.");
      
      // Strom sparen: Pins nach Bewegung abschalten
      // (Sonst bleibt eine Spule unter Strom und der Motor wird heiß)
      digitalWrite(8, LOW);
      digitalWrite(9, LOW);
      digitalWrite(10, LOW);
      digitalWrite(11, LOW);
    }
  }
}