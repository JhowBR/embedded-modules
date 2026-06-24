#include "hcsr04.h"
#include <Arduino.h>

static int _trigPin;
static int _echoPin;

void setupHcSr04(int trigPin, int echoPin) {
  _trigPin = trigPin;
  _echoPin = echoPin;
  pinMode(_trigPin, OUTPUT);
  pinMode(_echoPin, INPUT);
}

float readDistanceCm() {
  digitalWrite(_trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(_trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(_trigPin, LOW);

  long duration = pulseIn(_echoPin, HIGH, 30000); // timeout 30ms (~5m)
  if (duration == 0) return -1; // sem resposta

  return duration * 0.0343 / 2.0;
}

void loopHcSr04() {
  float distance = readDistanceCm();

  if (distance < 0) {
    Serial.println("Sem leitura (objeto muito longe ou ausente)");
  } else {
    Serial.print("Distancia: ");
    Serial.print(distance);
    Serial.println(" cm");
  }

  delay(500);
}
