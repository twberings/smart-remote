#include "connectionhandler.hpp"
#include "OThread.h"

bool ConnectionHandler::setTLV(const char *TLV) {
  size_t len = strlen(TLV);
  if (len == 0 || (len % 2) != 0 ||
      (len / 2) > OT_OPERATIONAL_DATASET_MAX_LENGTH) {
    return false;
  }

  otOperationalDatasetTlvs tlvs = {};
  for (size_t i = 0; i < len / 2; i++) {
    unsigned int byte;
    if (sscanf(TLV + 2 * i, "%2x", &byte) != 1) {
      return false;
    }
    tlvs.mTlvs[i] = (uint8_t)byte;
  }
  tlvs.mLength = len / 2;

  otOperationalDataset d;
  if (otDatasetParseTlvs(&tlvs, &d) != OT_ERROR_NONE) {
    return false;
  }

  dataset.clear();
  if (d.mComponents.mIsNetworkNamePresent)
    dataset.setNetworkName(d.mNetworkName.m8);
  if (d.mComponents.mIsExtendedPanIdPresent)
    dataset.setExtendedPanId(d.mExtendedPanId.m8);
  if (d.mComponents.mIsNetworkKeyPresent)
    dataset.setNetworkKey(d.mNetworkKey.m8);
  if (d.mComponents.mIsChannelPresent)
    dataset.setChannel(d.mChannel);
  if (d.mComponents.mIsPanIdPresent)
    dataset.setPanId(d.mPanId);

  return true;
}

void ConnectionHandler::connect() {
  openthread.begin(false);
  openthread.commitDataSet(dataset);
  openthread.networkInterfaceUp();
  openthread.start();
}

ot_device_role_t ConnectionHandler::getRole() {
  return openthread.otGetDeviceRole();
}
