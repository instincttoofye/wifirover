#include "RequestHandler.h"
#include "ServoController.h"

ServoController servoController;
RequestHandler requestHandler(servoController);

void setup() {
  servoController.init();  
  
  requestHandler.init();
  
}



void loop() {
  requestHandler.handle();
}
