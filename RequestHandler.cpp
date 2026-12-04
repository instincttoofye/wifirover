#include "RequestHandler.h"

void forward();
void back();
void turnLeft();
void turnRight();
void stop();

void RequestHandler::init()
{
    Serial.begin(115200);
    Serial.println("Connecting to wifi...");
    WiFi.begin(ssid, password);

    while (WiFi.status() != WL_CONNECTED)
    {
        delay(500);
    }

    while (WiFi.localIP() == IPAddress(0, 0, 0, 0))
    {
        delay(500);
    }

    Serial.print("Arduino IP: ");
    Serial.println(WiFi.localIP());

    server.begin();
}

void RequestHandler::handle() {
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