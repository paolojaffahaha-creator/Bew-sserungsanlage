#include <Stepper.h>

#define SCHRITTE_UMDREHUNG 2048  // Standard für 28BYJ-48

// Anschlüsse am Arduino
Stepper motor(SCHRITTE_UMDREHUNG, 29, 31, 33, 35);

void setup() {
  motor.setSpeed(10);  // Geschwindigkeit einstellen (10 RPM)
}

void loop() {
  motor.step(20*SCHRITTE_UMDREHUNG);   // Eine Umdrehung im Uhrzeigersinn
  delay(1000);
  motor.step(-20*SCHRITTE_UMDREHUNG);  // Eine Umdrehung gegen den Uhrzeigersinn
  delay(1000);
}
