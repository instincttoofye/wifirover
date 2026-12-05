#pragma once

#include <Servo.h>
#include  <Arduino.h>

class ServoController {
    public:
        void forward();
        void back();
        void turnLeft();
        void turnRight();
        void stop();
        void init();

    private:
        Servo leftServo;
        Servo rightServo;
        static constexpr int leftPin = 9;
        static constexpr int rightPin = 10;
};