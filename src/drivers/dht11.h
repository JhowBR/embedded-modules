#pragma once

void setupDht11(int dataPin);
void loopDht11();
float dht11ReadTemperature();
float dht11ReadHumidity();
