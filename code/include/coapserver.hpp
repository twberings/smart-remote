#pragma once
#include "OThreadCoAP.h"

class CoAPServer {
public:
  bool begin();

private:
  // static CoAPServer *instance;
  static void handleStatic(OThreadCoAPRequest &req, OThreadCoAPResponse &resp,
                           void *ctx);

  // void handle(OThreadCoAPRequest &req, OThreadCoAPResponse &resp);
};
