/*
  Bonezegei_TSL2561 Library
  TSL2561 I2C Digital Light Sensor Driver
  Author: Bonezegei (Jofel Batutay)
  Date: November 26, 2026
*/

#include "Bonezegei_TSL2561.h"

Bonezegei_TSL2561::Bonezegei_TSL2561(uint8_t address) {
    _address = address;
}

bool Bonezegei_TSL2561::begin() {
    Wire.begin();

    // Power on the sensor
    if (!writeRegister(TSL2561_REG_CONTROL, TSL2561_POWER_ON)) {
        return false; // Connection failed or sensor not found
    }

    // Set default timing (Gain 1x, 402ms integration time)
    if (!writeRegister(TSL2561_REG_TIMING, TSL2561_INTEGRATION_402MS)) {
        return false;
    }

    delay(10);
    return true;
}

float Bonezegei_TSL2561::readLux() {
    uint16_t ch0 = 0; // Broadband (Visible + IR)
    uint16_t ch1 = 0; // Infrared only

    // Read both 16-bit ADC channels
    if (!readRegister16(TSL2561_REG_DATA0LOW, ch0) ||
        !readRegister16(TSL2561_REG_DATA1LOW, ch1)) {
        return -1.0f; // Return error value if sensor reading fails
    }

    // Avoid division by zero in complete darkness
    if (ch0 == 0) {
        return 0.0f;
    }

    // Calculate Lux using TSL2561 datasheet empirical formula (T/FN/CL package, 1x gain, 402ms)
    float ratio = (float)ch1 / (float)ch0;
    float lux = 0.0f;

    if (ratio <= 0.50f) {
        lux = (0.0304f * ch0) - (0.062f * ch0 * powf(ratio, 1.4f));
    } else if (ratio <= 0.61f) {
        lux = (0.0224f * ch0) - (0.031f * ch1);
    } else if (ratio <= 0.80f) {
        lux = (0.0128f * ch0) - (0.0153f * ch1);
    } else if (ratio <= 1.30f) {
        lux = (0.00146f * ch0) - (0.00112f * ch1);
    } else {
        lux = 0.0f;
    }

    return lux;
}

bool Bonezegei_TSL2561::writeRegister(uint8_t reg, uint8_t value) {
    Wire.beginTransmission(_address);
    Wire.write(TSL2561_COMMAND_BIT | reg);
    Wire.write(value);
    return (Wire.endTransmission() == 0);
}

bool Bonezegei_TSL2561::readRegister16(uint8_t reg, uint16_t &value) {
    Wire.beginTransmission(_address);
    Wire.write(TSL2561_COMMAND_BIT | reg);
    if (Wire.endTransmission() != 0) {
        return false;
    }

    // Request 2 bytes of data from sensor (Little-Endian)
    Wire.requestFrom((int)_address, 2);
    if (Wire.available() == 2) {
        uint8_t lsb = Wire.read();
        uint8_t msb = Wire.read();
        value = ((uint16_t)msb << 8) | lsb;
        return true;
    }

    return false;
}