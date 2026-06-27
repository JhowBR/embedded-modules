#include "mqtt_publisher.h"
#include <Arduino.h>
#include <WiFi.h>
#include <PubSubClient.h>
#include "../config.h"

static WiFiClient   _wifiClient;
static PubSubClient _mqttClient(_wifiClient);

void setupMqtt() {
  _mqttClient.setServer(MQTT_HOST, MQTT_PORT);
}

void ensureMqttConnected() {
  if (_mqttClient.connected()) return;

  Serial.print("Conectando ao MQTT...");
  while (!_mqttClient.connect(MQTT_CLIENT_ID, MQTT_USER, MQTT_PASSWORD)) {
    Serial.print(".");
    delay(1000);
  }
  Serial.println(" conectado!");
}

void publishSensorData(float temperature, float humidity) {
  char payload[64];
  snprintf(payload, sizeof(payload),
    "{\"temperature\":%.1f,\"humidity\":%.1f}",
    temperature, humidity);

  _mqttClient.publish(MQTT_TOPIC, payload);
  Serial.print("Publicado: ");
  Serial.println(payload);
}
