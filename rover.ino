#include <Servo.h>
#include "RequestHandler.h"

Servo leftServo;
Servo rightServo;
RequestHandler requestHandler;

const int leftPin = 9;
const int rightPin = 10;


void setup() {
  

  leftServo.attach(leftPin);
  rightServo.attach(rightPin);

  leftServo.writeMicroseconds(1500);
  rightServo.writeMicroseconds(1500);
  
  requestHandler.init();
  
}

void forward () {
  leftServo.writeMicroseconds(1750);
  rightServo.writeMicroseconds(1750);
}

void back() {
  leftServo.writeMicroseconds(1350);
  rightServo.writeMicroseconds(1350);
}

void turnLeft() {
  leftServo.writeMicroseconds(1350);
  rightServo.writeMicroseconds(1750);
}

void turnRight() {
  leftServo.writeMicroseconds(1750);
  rightServo.writeMicroseconds(1350);
}

void stop() {
  leftServo.writeMicroseconds(1500);
  rightServo.writeMicroseconds(1500);
}

void loop() {
  requestHandler.handle();
}
