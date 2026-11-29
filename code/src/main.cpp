#include "coapserver.hpp"
#include "connectionhandler.hpp"
#include <Arduino.h>

ConnectionHandler thread;
CoAPServer server;

void setup() {
  Serial.begin(115200);
  thread.setTLV(
      );
  thread.connect();
  while (thread.getRole() < OT_ROLE_CHILD) {
    delay(500);
  }
  server.begin();
}

void loop() {
  Serial.println(thread.getRole());
  delay(5000);
}
