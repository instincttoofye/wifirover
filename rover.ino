#include <Servo.h>
#include <WiFiS3.h>
#include "Config.h"

Servo leftServo;
Servo rightServo;
WiFiServer server(80);

const int leftPin = 9;
const int rightPin = 10;


void setup() {
  Serial.begin(115200);
  Serial.println("Connecting to wifi...");
  WiFi.begin(ssid, password);

  leftServo.attach(leftPin);
  rightServo.attach(rightPin);

  leftServo.writeMicroseconds(1500);
  rightServo.writeMicroseconds(1500);
  
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
  }

  while (WiFi.localIP() == IPAddress(0, 0, 0, 0)) {
    delay(500);
  }

  Serial.print("Arduino IP: ");
  Serial.println(WiFi.localIP());

  server.begin();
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
  WiFiClient client = server.available();

  if (client && client.available()) {
    String request = client.readStringUntil('\n');

    Serial.println(request);

    if (request.startsWith("GET /rover/forward ")) {
      forward();
    }
    else if (request.startsWith("GET /rover/left ")) {
      turnLeft();
    }
    else if (request.startsWith("GET /rover/right ")) {
      turnRight();
    }
    else if (request.startsWith("GET /rover/back ")) {
      back();
    }
    else if (request.startsWith("GET /rover/stop ")) {
      stop();
    }

    client.println("HTTP/1.1 200 OK");
    client.println("Content-Type: text/plain");
    client.println("Connection: close");
    client.println();
    client.println("OK");
    client.stop();
  }
}
