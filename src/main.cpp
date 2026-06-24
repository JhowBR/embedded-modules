#include <Arduino.h>
#include <DHT.h>

// ── LED embutido ──────────────────────────────────────────

void blinkLed() {
  digitalWrite(2, HIGH);
  Serial.println("LED on");
  delay(1000);
  digitalWrite(2, LOW);
  Serial.println("LED off");
  delay(1000);
}

// ── HC-SR04 ───────────────────────────────────────────────

#define TRIG_PIN 13
#define ECHO_PIN 35

void setupHcSr04() {
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
}

float readDistanceCm() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH, 30000); // timeout 30ms (~5m)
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

// ── DHT11 ────────────────────────────────────────────────

#define DHT_PIN  18
#define DHT_TYPE DHT11

DHT dht(DHT_PIN, DHT_TYPE);

void setupDht11() {
  dht.begin();
}

void loopDht11() {
  float humidity    = dht.readHumidity();
  float temperature = dht.readTemperature();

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


// ── Setup & Loop ──────────────────────────────────────────
void setup() {
  Serial.begin(115200);
  pinMode(2, OUTPUT);
  //setupHcSr04();
  setupDht11();
  delay(2000); // aguarda DHT11 estabilizar
}

void loop() {
  //loopHcSr04();
  loopDht11();
}
