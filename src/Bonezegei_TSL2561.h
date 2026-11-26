/*
  TSL2561 I2C Digital Light Sensor Driver
  Author: Bonezegei (Jofel Batutay)
  Date: November 26, 2026
*/

#ifndef _BONEZEGEI_TSL2561_H_
#define _BONEZEGEI_TSL2561_H_

#include <Arduino.h>
#include <Wire.h>
#include <math.h>

// TSL2561 I2C Default Addresses
#define TSL2561_ADDR_LOW   0x29  // ADDR pin connected to GND
#define TSL2561_ADDR_FLOAT 0x39  // ADDR pin floating (Default)
#define TSL2561_ADDR_HIGH  0x49  // ADDR pin connected to VCC

// TSL2561 Command and Register Definitions
#define TSL2561_COMMAND_BIT       0x80
#define TSL2561_REG_CONTROL       0x00
#define TSL2561_REG_TIMING        0x01
#define TSL2561_REG_ID            0x0A
#define TSL2561_REG_DATA0LOW      0x0C
#define TSL2561_REG_DATA1LOW      0x0E

// Operational Values
#define TSL2561_POWER_ON          0x03
#define TSL2561_POWER_OFF         0x00
#define TSL2561_INTEGRATION_402MS 0x02  // Gain 1x, 402ms integration time

class Bonezegei_TSL2561 {
public:
    Bonezegei_TSL2561(uint8_t address = TSL2561_ADDR_FLOAT);

    // Initialize I2C and sensor
    bool begin();

    // Read illuminance value in Lux
    float readLux();

private:
    uint8_t _address;

    bool writeRegister(uint8_t reg, uint8_t value);
    bool readRegister16(uint8_t reg, uint16_t &value);
};

#endif