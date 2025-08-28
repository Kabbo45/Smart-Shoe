#include <Wire.h>
#include "MAX30100_PulseOximeter.h"
#define REPORTING_PERIOD_MS     1000
const int lm35_pin = A0;
float temperature;
PulseOximeter pox;
uint32_t lastBeat;
bool hasBeat;

void onBeatDetected()
{
  Serial.println("Beat!");
  hasBeat = true;
  lastBeat = millis();
}

void setup()
{
  Serial.begin(115200);
  pinMode(lm35_pin, INPUT);
  if (!pox.begin()) {
    Serial.println("FAILED");
    while (1);
  }
  pox.setOnBeatDetectedCallback(onBeatDetected);
  pox.setIRLedCurrent(MAX30100_LED_CURR_7_6MA);
}

void loop()
{
  pox.update();
  float bpm = pox.getHeartRate();
  int spo2 = pox.getSpO2();
  Serial.print("BPM: ");
  Serial.print(bpm);
  Serial.print(", SpO2: ");
  Serial.print(spo2);
  Serial.print(", Temperature: ");
  temperature = analogRead(lm35_pin) * 0.48828125;
  Serial.print(temperature);
  Serial.println("C");
  if (hasBeat) {
    uint32_t delta = millis() - lastBeat;
    Serial.print("Delta time since last beat in ms: ");
    Serial.println(delta);
    hasBeat = false;
  }
  delay(REPORTING_PERIOD_MS);
}
