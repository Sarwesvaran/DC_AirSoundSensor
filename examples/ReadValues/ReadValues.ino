#include <Arduino.h>
#include <Wire.h>
#include "DC_AirSoundSensor.h"

DC_AirSoundSensor sensor;
NodeData myData;

// --- CONFIGURATION ---
// Set to true if you compiled STM32 with OUTPUT_MODE 0
// Set to false if you compiled STM32 with OUTPUT_MODE 1
#define USE_I2C_CONNECTION  true 

void setup() {
  Serial.begin(115200);
  Serial.println("Starting Weather Node...");

  if (USE_I2C_CONNECTION) {
    // I2C Mode
    // Connect ESP32 SDA to STM32 PB11
    // Connect ESP32 SCL to STM32 PB10
    sensor.begin(&Wire, 0x08); 
  } else {
    // UART Mode
    // Connect ESP32 RX to STM32 PA2
    // Connect ESP32 TX to STM32 PA3
    Serial2.begin(115200); 
    sensor.begin(&Serial2);
  }
}

void loop() {
  // Read Sensor
  if (sensor.read(myData)) {
    Serial.printf("PM2.5: %d | PM10: %d | Sound: %.2f dB | AQI: %d\n", 
                  myData.pm25, myData.pm10, myData.dbA, myData.aqi);
  } else {
    Serial.println("Error: Failed to read from STM32");
  }

  // Example: Sleep for 10 seconds then wake up
  /*
  sensor.sleep();
  Serial.println("Sensor Sleeping...");
  delay(10000);
  sensor.wake();
  Serial.println("Sensor Waking...");
  */

  delay(2000);
}