#include "coapserver.hpp"
#include "OThreadCoAP.h"

bool CoAPServer::begin() {
  // instance = this;
  OThreadCoAPServer.on("hello", OT_COAP_METHOD_GET, &CoAPServer::handleStatic);
  return OThreadCoAPServer.begin();
}

void CoAPServer::handleStatic(OThreadCoAPRequest &req,
                              OThreadCoAPResponse &resp, void *ctx) {
  (void)ctx;
  if (req.method() != OT_COAP_REQ_GET) {
    resp.setCode(OT_COAP_RESP_METHOD_NA);
    resp.send();
    return;
  }
  resp.setCode(OT_COAP_RESP_OK);
  resp.setPayload("Hello from CoAP!");
  resp.send();
}
