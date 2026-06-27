#pragma once

void setupMqtt();
void ensureMqttConnected();
void publishSensorData(float temperature, float humidity);
