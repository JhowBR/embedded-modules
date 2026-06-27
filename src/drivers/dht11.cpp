#include "dht11.h"
#include <Arduino.h>
#include <DHT.h>

#define DHT_TYPE DHT11

static DHT* _dht = nullptr;

void setupDht11(int dataPin) {
  static DHT instance(dataPin, DHT_TYPE);
  _dht = &instance;
  _dht->begin();
}

void loopDht11() {
  float humidity    = _dht->readHumidity();
  float temperature = _dht->readTemperature();

  if (isnan(humidity) || isnan(temperature)) {
    Serial.println("DHT11: falha na leitura");
    return;
  }

  Serial.print("Temperatura: ");
  Serial.print(temperature);
  Serial.print(" C  |  Umidade: ");
  Serial.print(humidity);
  Serial.println(" %");

  delay(2000); // DHT11 precisa de no minimo 1s entre leituras
}

float dht11ReadTemperature() {
  return _dht->readTemperature();
}

float dht11ReadHumidity() {
  return _dht->readHumidity();
}