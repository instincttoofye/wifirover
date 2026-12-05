#include "RequestHandler.h"
#include "ServoController.h"

/*void forward();
void back();
void turnLeft();
void turnRight();
void stop();*/

RequestHandler::RequestHandler(ServoController& controller)
    : servoController(controller) {}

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
      servoController.forward();
    }
    else if (request.startsWith("GET /rover/left ")) {
      servoController.turnLeft();
    }
    else if (request.startsWith("GET /rover/right ")) {
      servoController.turnRight();
    }
    else if (request.startsWith("GET /rover/back ")) {
      servoController.back();
    }
    else if (request.startsWith("GET /rover/stop ")) {
      servoController.stop();
    }

    client.println("HTTP/1.1 200 OK");
    client.println("Content-Type: text/plain");
    client.println("Connection: close");
    client.println();
    client.println("OK");
    client.stop();
  }
}