#include <Arduino.h>
#include "pins.h"
#include "config.h"
#include "drivers/wifi.h"
#include "drivers/mqtt_publisher.h"
#include "drivers/dht11.h"

void setup() {
  Serial.begin(115200);
  setupWifi();
  setupMqtt();
  setupDht11(PIN_DHT11_DATA);
  delay(2000); // aguarda DHT11 estabilizar
}

void loop() {
  ensureWifiConnected();
  ensureMqttConnected();

  float humidity    = dht11ReadHumidity();
  float temperature = dht11ReadTemperature();

  if (!isnan(temperature) && !isnan(humidity)) {
    publishSensorData(temperature, humidity);
  }

  delay(2000);
}

