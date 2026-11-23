// DS1307 and TM1637 experiment, adapted from the course RTCtester.
#include <Wire.h>
#include <RTClib.h>
#include "src/DHT.h"
#include <TM1637.h>

constexpr int GROUP_NUMBER = 16;  // 实验组号（1–99）。
static_assert(GROUP_NUMBER >= 1 && GROUP_NUMBER <= 99, "Group number must be 1-99");

// 时钟在走但时间有误时，改成 true 后重新编译上传校时。
constexpr bool SET_CLOCK_FROM_BUILD_TIME = false;
constexpr uint8_t CLK_PIN = 10;
constexpr uint8_t DIO_PIN = 9;
constexpr uint8_t DHT_PIN = 2;
constexpr unsigned long DHT_READ_INTERVAL_MS = 2000;

RTC_DS1307 rtc;
TM1637 display(CLK_PIN, DIO_PIN);
DHT dht(DHT_PIN, DHT11);

void printTwoDigits(uint8_t value) {
  if (value < 10) {
    Serial.print('0');
  }
  Serial.print(value);
}

void printGroup() {
  Serial.print(F("Group "));
  printTwoDigits(GROUP_NUMBER);
}

// 串口校时格式：SET 2026-11-23T20:51:32，行尾使用换行符。
void syncClockFromSerial() {
  if (!Serial.available()) {
    return;
  }

  char command[26];
  size_t size = Serial.readBytesUntil('\n', command, sizeof(command) - 1);
  if (size > 0 && command[size - 1] == '\r') {
    --size;
  }
  command[size] = '\0';
  if (size != 23 || strncmp(command, "SET 20", 6) != 0) {
    return;
  }

  const char *stamp = command + 4;
  const char format[] = "dddd-dd-ddTdd:dd:dd";
  for (uint8_t i = 0; i < sizeof(format) - 1; ++i) {
    if (format[i] == 'd' ? (stamp[i] < '0' || stamp[i] > '9') : stamp[i] != format[i]) {
      return;
    }
  }

  const DateTime requested(stamp);
  if (requested.month() < 1 || requested.month() > 12 || !requested.isValid()) {
    printGroup();
    Serial.println(F(" | Invalid date or time."));
    return;
  }

  rtc.adjust(requested);
  printGroup();
  Serial.println(F(" | DS1307 synchronized."));
}

void appendDhtReadings() {
  static unsigned long lastReadMs = 0;
  static float humidity = NAN;
  static float temperature = NAN;

  const unsigned long nowMs = millis();
  if (nowMs - lastReadMs >= DHT_READ_INTERVAL_MS) {
    humidity = dht.readHumidity();
    temperature = dht.readTemperature();
    lastReadMs = millis();
  }
  if (!isnan(humidity) && !isnan(temperature)) {
    Serial.print(F(" | Humidity: "));
    Serial.print(humidity, 2);
    Serial.print(F("% RH | Temperature: "));
    Serial.print(temperature, 2);
    Serial.print(F(" C"));
  }
}

void setup() {
  Serial.begin(9600);
  Serial.setTimeout(150);
  Wire.begin();
#if defined(WIRE_HAS_TIMEOUT)
  Wire.setWireTimeout(25000, true);
#endif
  dht.begin();
  if (!rtc.begin()) {
    printGroup();
    Serial.println(F(" | DS1307 not detected. Check 5V, GND, SDA=A4 and SCL=A5."));
    while (true) {
      delay(1000);
    }
  }

  if (SET_CLOCK_FROM_BUILD_TIME || !rtc.isrunning() || !rtc.now().isValid()) {
    rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
    printGroup();
    Serial.println(F(" | DS1307 set to sketch build time."));
  }

  display.set(BRIGHT_TYPICAL);
  display.point(POINT_OFF);
  display.init();
}

void loop() {
  syncClockFromSerial();
  const DateTime now = rtc.now();
  printGroup();
  if (!now.isValid()) {
    display.point(POINT_OFF);
    display.clearDisplay();
    Serial.println(F(" | DS1307 returned an invalid time."));
  } else {
    const uint8_t minute = now.minute();
    int8_t digits[4] = {
      static_cast<int8_t>(GROUP_NUMBER / 10),
      static_cast<int8_t>(GROUP_NUMBER % 10),
      static_cast<int8_t>(minute / 10),
      static_cast<int8_t>(minute % 10)
    };
    display.point(POINT_ON);
    display.display(digits);

    Serial.print(F(" | Time: "));
    printTwoDigits(now.hour());
    Serial.print(':');
    printTwoDigits(minute);
    Serial.print(':');
    printTwoDigits(now.second());
    Serial.print(F(" | Display: "));
    printTwoDigits(GROUP_NUMBER);
    Serial.print(':');
    printTwoDigits(minute);
    appendDhtReadings();
    Serial.println();
  }
  delay(1000);
}
