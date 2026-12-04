#pragma once

#include <Arduino.h>
#include <WiFiS3.h>
#include "Config.h"

class RequestHandler {
    public:
        void init();
        void handle();

    private:
        WiFiServer server{80};
};