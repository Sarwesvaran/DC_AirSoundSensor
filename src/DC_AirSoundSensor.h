#ifndef DC_AIR_SOUND_SENSOR_H
#define DC_AIR_SOUND_SENSOR_H

#include <Arduino.h>
#include <Wire.h>

// Data Structure (Matches STM32)
struct __attribute__((packed)) NodeData {
  uint16_t pm25;
  uint16_t pm10;
  uint16_t aqi;
  float dbA;
};

class DC_AirSoundSensor {
  public:
    DC_AirSoundSensor();

    // Init for I2C (Wire)
    // addr: Must match the I2C_SLAVE_ADDR defined in STM32 code
    void begin(TwoWire *wirePtr, uint8_t i2cAddr = 0x08);
    
    // Init for UART (Serial)
    void begin(HardwareSerial *serialPtr);

    // Read Data into struct
    bool read(NodeData &dataPtr);

    // Power Management
    void sleep();
    void wake();

  private:
    TwoWire *_wire;
    HardwareSerial *_serial;
    bool _isI2C;
    uint8_t _addr;

    void sendCmd(uint8_t cmd);
};

#endif