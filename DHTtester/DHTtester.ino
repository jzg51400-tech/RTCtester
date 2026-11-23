// Adapted from the DHTtester example by ladyada (public domain).
#include <Arduino.h>
#include "src/DHT.h"

constexpr int GROUP_NUMBER = 16;  // 实验组号（1–99）。
static_assert(GROUP_NUMBER >= 1 && GROUP_NUMBER <= 99, "Group number must be 1-99");

constexpr uint8_t DHT_PIN = 2;
constexpr unsigned long SAMPLE_INTERVAL_MS = 2000;
constexpr unsigned long SLOW_INTERVAL_MS = 1400;
constexpr unsigned long FAST_INTERVAL_MS = 150;

DHT dht(DHT_PIN, DHT11);
unsigned long lastSampleMs = 0;
unsigned long lastToggleMs = 0;
unsigned long toggleIntervalMs = 0;
bool ledOn = false;

void printGroup() {
  Serial.print(F("Group "));
  if (GROUP_NUMBER < 10) {
    Serial.print('0');
  }
  Serial.print(GROUP_NUMBER);
}

unsigned long intervalForTemperature(float temperatureC) {
  const float fraction = constrain(temperatureC, 0.0f, 50.0f) / 50.0f;
  const float reduction = (SLOW_INTERVAL_MS - FAST_INTERVAL_MS) * fraction;
  return SLOW_INTERVAL_MS - static_cast<unsigned long>(reduction + 0.5f);
}

void readAndReport() {
  const float humidity = dht.readHumidity();
  const float temperatureC = dht.readTemperature();

  printGroup();
  if (isnan(humidity) || isnan(temperatureC)) {
    toggleIntervalMs = 0;
    ledOn = false;
    digitalWrite(LED_BUILTIN, LOW);
    Serial.println(F(" | DHT11 read failed. Check 5V, GND and D2."));
    return;
  }

  if (toggleIntervalMs == 0) {
    lastToggleMs = millis();
  }
  toggleIntervalMs = intervalForTemperature(temperatureC);

  const float temperatureF = dht.convertCtoF(temperatureC);
  const float heatIndexC = dht.computeHeatIndex(temperatureC, humidity, false);
  Serial.print(F(" | Humidity: "));
  Serial.print(humidity, 2);
  Serial.print(F("% RH | Temperature: "));
  Serial.print(temperatureC, 2);
  Serial.print(F(" C / "));
  Serial.print(temperatureF, 2);
  Serial.print(F(" F | Heat index: "));
  Serial.print(heatIndexC, 2);
  Serial.print(F(" C / "));
  Serial.print(dht.convertCtoF(heatIndexC), 2);
  Serial.print(F(" F | LED interval: "));
  Serial.print(toggleIntervalMs);
  Serial.println(F(" ms"));
}

void setup() {
  Serial.begin(9600);
  pinMode(LED_BUILTIN, OUTPUT);
  digitalWrite(LED_BUILTIN, LOW);
  dht.begin();
  lastSampleMs = millis();
}

void loop() {
  if (millis() - lastSampleMs >= SAMPLE_INTERVAL_MS) {
    readAndReport();
    lastSampleMs = millis();
  }

  const unsigned long now = millis();
  if (toggleIntervalMs != 0 && now - lastToggleMs >= toggleIntervalMs) {
    lastToggleMs = now;
    ledOn = !ledOn;
    digitalWrite(LED_BUILTIN, ledOn ? HIGH : LOW);
  }
}
