#include <Servo.h>

Servo myServo;

void setup() {
  myServo.attach(9);  // Signalpin mit Pin 9 verbunden
  Serial.begin(9600);
}

void loop() {
  // Dreht den Servo von 0 bis 180 Grad
  for (int pos = 0; pos <= 180; pos += 1) {
    myServo.write(pos);
    delay(15);  // kleine Pause, damit der Servo Zeit hat
  }

  delay(500);

  // Dreht den Servo von 180 zurück zu 0 Grad
  for (int pos = 180; pos >= 0; pos -= 1) {
    myServo.write(pos);
    delay(15);
  }

  delay(500);
}
          