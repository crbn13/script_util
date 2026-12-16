/* Simple demonstration of setting and printing the current time */
/* The initial time will need to come from an RTC, NTP, or user */

/* Released to the public domain by Earle F. Philhower, III <earlephilhower@yahoo.com> */

#include <time.h>
#include <sys/time.h>
#include <stdlib.h>

static const int schedulePin = 2;
#ifndef LED_BUILTIN
static const int statusLedPin = 25;
#else
static const int statusLedPin = LED_BUILTIN;
#endif
static char serialLine[32];
static size_t serialLineLen = 0;

void flashStatusLedForFiveSeconds() {
  unsigned long startMs = millis();
  bool ledOn = false;

  while (millis() - startMs < 5000) {
    ledOn = !ledOn;
    digitalWrite(statusLedPin, ledOn ? HIGH : LOW);
    delay(100);
  }

  digitalWrite(statusLedPin, LOW);
}

bool trySetTimeFromUnix(const char *line) {
  char *endPtr = nullptr;
  unsigned long long epoch = strtoull(line, &endPtr, 10);

  // Reject empty strings or non-numeric input.
  if (endPtr == line || *endPtr != '\0') {
    return false;
  }

  time_t nowBeforeSet;
  time(&nowBeforeSet);

  time_t newEpoch = static_cast<time_t>(epoch);
  long long deltaSeconds = static_cast<long long>(newEpoch) - static_cast<long long>(nowBeforeSet);
  if (deltaSeconds < 0) {
    deltaSeconds = -deltaSeconds;
  }

  struct timeval tv;
  tv.tv_sec = newEpoch;
  tv.tv_usec = 0;
  settimeofday(&tv, nullptr);

  if (deltaSeconds > 60) {
    Serial.println("Time jump > 60s detected, flashing LED for 5s.");
    flashStatusLedForFiveSeconds();
  }

  return true;
}

void processSerialTimeInput() {
  while (Serial.available() > 0) {
    char ch = static_cast<char>(Serial.read());

    if (ch == '\r') {
      continue;
    }

    if (ch == '\n') {
      serialLine[serialLineLen] = '\0';
      if (serialLineLen > 0) {
        if (trySetTimeFromUnix(serialLine)) {
          Serial.print("Time updated from Unix epoch: ");
          Serial.println(serialLine);
        } else {
          Serial.println("Invalid input. Send Unix time like: 1765432100");
        }
      }
      serialLineLen = 0;
      continue;
    }

    if (serialLineLen < sizeof(serialLine) - 1) {
      serialLine[serialLineLen++] = ch;
    } else {
      // Input too long; reset buffer to avoid partial parses.
      serialLineLen = 0;
      Serial.println("Input too long. Send only Unix epoch seconds.");
    }
  }
}

void setup() {
  Serial.begin(115200);
  delay(1000);

  pinMode(schedulePin, OUTPUT);
  pinMode(statusLedPin, OUTPUT);
  digitalWrite(statusLedPin, LOW);

  digitalWrite(schedulePin, HIGH);
  delay(2000);
  digitalWrite(schedulePin, LOW);

  // UK local time with DST transitions (GMT in winter, BST in summer).
  setenv("TZ", "GMT0BST,M3.5.0/1,M10.5.0/2", 1);
  tzset();

  struct timeval tv;

  tv.tv_sec = 0; // unix epoch time 0
  tv.tv_usec = 0;
  settimeofday(&tv, nullptr);

  Serial.println("Send Unix/POSIX time over Serial, then press Enter.");
  Serial.println("Example: 1765432100");
}

void loop() {
  processSerialTimeInput();

  time_t now;
  char buff[80];

  time(&now);
  struct tm tmstruct;
  localtime_r(&now, &tmstruct);

  bool pinHighWindow = (tmstruct.tm_hour >= 7) && (tmstruct.tm_hour < 9);
  digitalWrite(schedulePin, pinHighWindow ? HIGH : LOW);

  strftime(buff, sizeof(buff), "%c", &tmstruct);
  Serial.println(buff);
  delay(1000);
}
