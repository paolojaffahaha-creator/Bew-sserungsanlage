#include "WasserMarsch.h"

WasserMarsch::WasserMarsch(int ServoPin, int PumpenPin)
: _Servopin(ServoPin),
  _Pumpe(PumpenPin) {
}

void WasserMarsch::init() {
  // Pumpe
  pinMode(_Pumpe, OUTPUT);
  digitalWrite(_Pumpe, LOW);

  // Servo
  _myServo.attach(_Servopin);

  // definierter Startzustand
  zustand = FERTIG;
}


void WasserMarsch::ausrichten(Position ausrichtung) {
  int winkel = _winkelWerte[ausrichtung];
  _myServo.write(winkel);

  pumpZaehler = 0;
  zeitmarke = millis();
  zustand = WARTEN_NACH_SERVO;
}

void WasserMarsch::servoPositionieren(Position pos) {
  _myServo.write(_winkelWerte[pos]);
}

void WasserMarsch::update() {
  if (zustand == FERTIG) return;

  unsigned long jetzt = millis();

  switch (zustand) {

    case WARTEN_NACH_SERVO:
      if (jetzt - zeitmarke >= 1000) {
        digitalWrite(_Pumpe, HIGH);
        zeitmarke = jetzt;
        zustand = PUMPE_AN;
      }
      break;

    case PUMPE_AN:
      if (jetzt - zeitmarke >= pumpdauer) {
        digitalWrite(_Pumpe, LOW);
        zeitmarke = jetzt;
        zustand = PUMPE_PAUSE;
      }
      break;

    case PUMPE_PAUSE:
      if (jetzt - zeitmarke >= pumppause) {
        pumpZaehler++;
        if (pumpZaehler >= 2) {
          zustand = FERTIG;
        } else {
          digitalWrite(_Pumpe, HIGH);
          zeitmarke = jetzt;
          zustand = PUMPE_AN;
        }
      }
      break;

    default:
      break;
  }
}


