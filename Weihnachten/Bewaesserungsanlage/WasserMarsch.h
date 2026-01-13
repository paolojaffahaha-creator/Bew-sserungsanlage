#pragma once
#include <Servo.h>
#include <Arduino.h>


class WasserMarsch {
  public:
    enum Position {
    LINKS = 0,
    MITTE = 1,
    RECHTS = 2};

    WasserMarsch(int ServoPin, int PumpenPin);
    void init();
    void servoPositionieren(Position pos);
    void ausrichten(Position ausrichtung);
    void update();

  private:

    enum Zustand {
    WARTEN_NACH_SERVO,
    PUMPE_AN,
    PUMPE_PAUSE,
    FERTIG
    };

    Zustand zustand = FERTIG;

    unsigned long zeitmarke = 0;
    int pumpZaehler = 0;

    int _Servopin;
    int _Pumpe;
    Servo _myServo;
    int _winkelWerte[3] = {5 , 80 , 170};

    Position _startPosition;
    unsigned long pumpdauer = 800;
    unsigned long pumppause = 1000;

};