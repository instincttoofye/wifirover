#include "ServoController.h"

void ServoController::forward () {
    leftServo.writeMicroseconds(1750);
    rightServo.writeMicroseconds(1750);
  }
  
  void ServoController::back() {
    leftServo.writeMicroseconds(1350);
    rightServo.writeMicroseconds(1350);
  }
  
  void ServoController::turnLeft() {
    leftServo.writeMicroseconds(1350);
    rightServo.writeMicroseconds(1750);
  }
  
  void ServoController::turnRight() {
    leftServo.writeMicroseconds(1750);
    rightServo.writeMicroseconds(1350);
  }
  
  void ServoController::stop() {
    leftServo.writeMicroseconds(1500);
    rightServo.writeMicroseconds(1500);
  }

  void ServoController::init() {
    leftServo.attach(leftPin);
    rightServo.attach(rightPin);

    leftServo.writeMicroseconds(1500);
    rightServo.writeMicroseconds(1500);
  }