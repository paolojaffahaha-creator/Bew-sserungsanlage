#include <Stepper.h>

// --- KONFIGURATION ---

// 1. Der Schalt-Pin (MOSFET)
const int MOS_PIN = 7; 

// 2. Der Stepper (28BYJ-48)
const int STEPS_PER_REV = 2048; 

// ACHTUNG: Hier nutzen wir andere Pins als 4-7, 
// damit Pin 7 für den Mosfet frei bleibt!
// Arduino Mega Digital Pins (hinten): 22, 23, 24, 25
// Reihenfolge für korrekte Funktion (1-3-2-4): 22, 24, 23, 25
Stepper myStepper(STEPS_PER_REV, 4, 8, 6, 5);

void setup() {
  // Mosfet Pin vorbereiten
  pinMode(MOS_PIN, OUTPUT);
  digitalWrite(MOS_PIN, LOW); // Sicherstellen, dass er aus startet

  // Serial starten
  Serial.begin(9600);
  
  // Stepper Speed (nicht zu schnell für 5V!)
  myStepper.setSpeed(10);

  Serial.println("--- KOMBISTEUERUNG BEREIT ---");
  Serial.println("Befehle:");
  Serial.println("1. Tippe 'an' oder 'aus' -> Schaltet Pin 7");
  Serial.println("2. Tippe eine Zahl (z.B. 1000) -> Dreht Motor");
}

void loop() {
  if (Serial.available() > 0) {
    
    String input = Serial.readStringUntil('\n');
    input.trim(); // Leerzeichen entfernen

    // --- LOGIK: Text oder Zahl? ---

    if (input.equalsIgnoreCase("an")) {
      digitalWrite(MOS_PIN, HIGH);
      Serial.println(">> MOSFET (Pin 7) ist AN");
    }
    else if (input.equalsIgnoreCase("aus") || input.equalsIgnoreCase("off")) {
      digitalWrite(MOS_PIN, LOW);
      Serial.println(">> MOSFET (Pin 7) ist AUS");
    }
    else {
      // Wir versuchen, es als Zahl zu interpretieren
      long steps = input.toInt();

      if (steps != 0) {
        Serial.print(">> Fahre Stepper: ");
        Serial.print(steps);
        Serial.println(" Schritte...");
        
        // Motor bewegen (Blockiert, bis er fertig ist!)
        myStepper.step(steps);
        
        Serial.println(">> Fertig.");
        
        // Optional: Spulen abschalten um Strom zu sparen/Wärme zu reduzieren
        digitalWrite(22, LOW); digitalWrite(23, LOW);
        digitalWrite(24, LOW); digitalWrite(25, LOW);
      }
      else {
        // Falls input 0 war oder ungültiger Text (z.B. "Hallo")
        if (input != "0") {
           Serial.println("Fehler: Bitte 'an', 'aus' oder eine Zahl eingeben.");
        }
      }
    }
  }
}