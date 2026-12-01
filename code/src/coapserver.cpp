#include "coapserver.hpp"
#include "OThreadCoAP.h"

CoAPServer *CoAPServer::instance = nullptr;
bool CoAPServer::begin() {
  instance = this;
  OThreadCoAPServer.on("hello", OT_COAP_METHOD_POST, &CoAPServer::handleStatic);
  return OThreadCoAPServer.begin();
}

String CoAPServer::receive() {
  auto rv = data;
  available = false;
  return rv;
}

void CoAPServer::handle(OThreadCoAPRequest &req, OThreadCoAPResponse &resp) {
  if (available) {
    resp.setCode(OT_COAP_RESP_INTERNAL_ERROR);
    resp.setPayload("Previous request is still being processed");
    resp.send();
    return;
  }
    data = req.payloadString();
    resp.setCode(OT_COAP_RESP_OK);
    resp.setPayload("Transmitting code");
    resp.send();
  available = true;
}
