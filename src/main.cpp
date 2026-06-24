#include <Arduino.h>
#include "pins.h"
#include "drivers/hcsr04.h"
#include "drivers/dht11.h"

void setup() {
  Serial.begin(115200);
  //setupHcSr04(PIN_HCSR04_TRIG, PIN_HCSR04_ECHO);
  setupDht11(PIN_DHT11_DATA);
  delay(2000); // aguarda DHT11 estabilizar
}

void loop() {
  //loopHcSr04();
  loopDht11();
}

