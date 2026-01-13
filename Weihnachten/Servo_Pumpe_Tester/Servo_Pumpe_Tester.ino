#include <Servo.h>

// Pins definieren
const int SERVO_PIN = 9;
const int PUMP_PIN = 10; // Umbenannt von RELAY_PIN, da du nun den 4N35 nutzt

// Konfiguration der Winkel
const int POS_1 = 0;   // Links
const int POS_2 = 60;   // Mitte
const int POS_3 = 150;  // Rechts

const int PUMP_TIME = 700; 

bool Pumpe_anmachen = true;

Servo myServo;
int currentAngle = POS_2; // Speichert die aktuelle Position

void setup() {
  Serial.begin(9600);
  
  pinMode(PUMP_PIN, OUTPUT);
  digitalWrite(PUMP_PIN, LOW); 

  // Servo einmalig im Setup fest verbinden
  myServo.attach(SERVO_PIN);
  myServo.write(currentAngle); 
  
  Serial.println("--- System bereit (Permanent Active) ---");
  Serial.println("Sende '1', '2' oder '3' zum Steuern.");
}

void loop() {
  if (Serial.available() > 0) {
    char input = Serial.read();
    int targetAngle = -1;

    // Eingabe prüfen
    if (input == '1') targetAngle = POS_1;
    else if (input == '2') targetAngle = POS_2;
    else if (input == '3') targetAngle = POS_3;
    
    // Falls eine valide Zahl eingegeben wurde und es eine neue Position ist
    if (targetAngle != -1) {
      
      // 1. Servo bewegen
      if (targetAngle != currentAngle) {
        Serial.print("Bewege zu Winkel: ");
        Serial.println(targetAngle);
        
        myServo.write(targetAngle);
        delay(600); // Zeit zum Erreichen der Position
        currentAngle = targetAngle;
      }

      // 2. Pumpe schalten (Servo bleibt aktiv!)
      Serial.println("Pumpe aktiv...");
      for (int i = 0; i <= 3; i++){
      if (Pumpe_anmachen){     
        digitalWrite(PUMP_PIN, HIGH);
      };
      
      delay(PUMP_TIME);
      
      digitalWrite(PUMP_PIN, LOW);
      delay(1500);
      };
      Serial.println("Vorgang beendet. Bereit.");
    }
  }
}