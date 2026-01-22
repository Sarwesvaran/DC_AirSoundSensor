#include "DC_AirSoundSensor.h"

// Commands
#define CMD_GET_DATA   0xA1
#define CMD_SLEEP      0xB1
#define CMD_WAKE       0xB2

DC_AirSoundSensor::DC_AirSoundSensor() {
  _wire = NULL;
  _serial = NULL;
}

void DC_AirSoundSensor::begin(TwoWire *wirePtr, uint8_t i2cAddr) {
  _isI2C = true;
  _wire = wirePtr;
  _addr = i2cAddr;
  _wire->begin();
}

void DC_AirSoundSensor::begin(HardwareSerial *serialPtr) {
  _isI2C = false;
  _serial = serialPtr;
}

bool DC_AirSoundSensor::read(NodeData &dataPtr) {
  if (_isI2C) {
    // I2C Mode: Request bytes
    uint8_t qty = _wire->requestFrom(_addr, (uint8_t)sizeof(NodeData));
    if (qty == sizeof(NodeData)) {
      _wire->readBytes((uint8_t*)&dataPtr, sizeof(NodeData));
      return true;
    }
  } else {
    // UART Mode: Send request, wait for response
    _serial->write(CMD_GET_DATA); 
    
    unsigned long start = millis();
    // Wait up to 100ms for response
    while (_serial->available() < sizeof(NodeData)) {
      if (millis() - start > 100) return false; 
    }
    
    _serial->readBytes((uint8_t*)&dataPtr, sizeof(NodeData));
    return true;
  }
  return false;
}

void DC_AirSoundSensor::sendCmd(uint8_t cmd) {
  if (_isI2C) {
    _wire->beginTransmission(_addr);
    _wire->write(cmd);
    _wire->endTransmission();
  } else {
    _serial->write(cmd);
  }
}

void DC_AirSoundSensor::sleep() { sendCmd(CMD_SLEEP); }
void DC_AirSoundSensor::wake()  { sendCmd(CMD_WAKE); }