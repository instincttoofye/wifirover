#pragma once

#include <Arduino.h>
#include <WiFiS3.h>
#include "Config.h"
#include "ServoController.h"

class RequestHandler {
    public:
        void init();
        void handle();
        RequestHandler(ServoController& controller);

    private:
        WiFiServer server{80};
        ServoController& servoController;
};