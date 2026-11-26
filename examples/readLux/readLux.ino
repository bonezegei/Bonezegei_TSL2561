#include <Bonezegei_TSL2561.h>

// Create sensor instance (Default address 0x39)
Bonezegei_TSL2561 lightSensor(TSL2561_ADDR_FLOAT);

void setup() {
  Serial.begin(115200);
  while (!Serial);

  Serial.println("Initializing TSL2561 Light Sensor...");

  if (!lightSensor.begin()) {
    Serial.println("Error: TSL2561 sensor not found! Check I2C connections.");
    while (1);
  }

  Serial.println("TSL2561 Initialized Successfully.");
}

void loop() {
  float lux = lightSensor.readLux();

  if (lux >= 0) {
    Serial.print("Light Intensity: ");
    Serial.print(lux);
    Serial.println(" lx");
  } else {
    Serial.println("Failed to read sensor data.");
  }

  delay(500);
}