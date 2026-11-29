#pragma once
#include "OThread.h"

class ConnectionHandler {
public:
  bool setTLV(const char* TLV);
  void connect();
  ot_device_role_t getRole();

private:
  DataSet dataset;
  OpenThread openthread;
};
