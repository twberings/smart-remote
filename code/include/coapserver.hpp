#pragma once
#include "OThreadCoAP.h"

class CoAPServer {
public:
  bool begin();
  bool isAvailable() { return available; }
  String receive();

private:
  static CoAPServer *instance;
  static void handleStatic(OThreadCoAPRequest &req, OThreadCoAPResponse &resp,
                           void *ctx) {
    (void)ctx;
    instance->handle(req, resp);
  }

  void handle(OThreadCoAPRequest &req, OThreadCoAPResponse &resp);
  volatile bool available = false;
  String data;
};

