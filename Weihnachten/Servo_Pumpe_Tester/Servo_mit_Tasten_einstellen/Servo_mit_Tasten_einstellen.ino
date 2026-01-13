#include <Servo.h>

// --- KONFIGURATION ---
const int SERVO_PIN = 9;      // Hier den Servo anschließen (PWM Pin)
const int BTN_UP_PIN = 34;     // Button für +10 Grad
const int BTN_DOWN_PIN = 40;   // Button für -10 Grad

Servo myServo;

// Startposition (Mitte)
int currentAngle = 90; 

// Speicher für den vorherigen Knopf-Zustand (gegen Flackern)
int lastUpState = LOW;
int lastDownState = LOW;

void setup() {
  Serial.begin(9600);
  Serial.println("--- SERVO MANUELL TESTEN ---");
  Serial.println("Button 1: +10 Grad | Button 2: -10 Grad");

  myServo.attach(SERVO_PIN);
  
  // Startposition anfahren
  myServo.write(currentAngle);
  Serial.print("Startposition: ");
  Serial.println(currentAngle);

  // Buttons initialisieren
  pinMode(BTN_UP_PIN, INPUT);
  pinMode(BTN_DOWN_PIN, INPUT);
}

void loop() {
  // 1. Button-Zustände lesen
  int upState = digitalRead(BTN_UP_PIN);
  int downState = digitalRead(BTN_DOWN_PIN);

  // --- LOGIK FÜR HOCH (+10) ---
  if (upState == HIGH && lastUpState == LOW) {
    currentAngle += 10;
    
    // Begrenzung (Clamping): Nicht über 180 gehen!
    if (currentAngle > 180) {
      currentAngle = 180;
      Serial.println("Maximalwert erreicht!");
    } else {
      Serial.print("Winkel: ");
      Serial.println(currentAngle);
    }
    
    myServo.write(currentAngle);
    delay(50); // Kleines Entprellen
  }

  // --- LOGIK FÜR RUNTER (-10) ---
  if (downState == HIGH && lastDownState == LOW) {
    currentAngle -= 10;
    
    // Begrenzung (Clamping): Nicht unter 0 gehen!
    if (currentAngle < 0) {
      currentAngle = 0;
      Serial.println("Minimalwert erreicht!");
    } else {
      Serial.print("Winkel: ");
      Serial.println(currentAngle);
    }
    
    myServo.write(currentAngle);
    delay(50); // Kleines Entprellen
  }

  // Zustände für den nächsten Loop speichern
  lastUpState = upState;
  lastDownState = downState;
}