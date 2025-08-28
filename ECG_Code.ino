#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_ADS1015.h>

#define ECG_PIN A0 // AD8232 output is connected to ESP8266 analog pin A0
#define ECG_SAMPLES 250 // number of ECG samples to read for each heart rate calculation
#define SERIAL_BAUDRATE 115200 // serial communication baud rate

Adafruit_ADS1115 ads1115; // initialize ADS1115 object
unsigned long lastCalcTime = 0; // timestamp of last heart rate calculation
int ecgSamples[ECG_SAMPLES]; // buffer to store ECG samples
int ecgIndex = 0; // index of the next sample to be written to the buffer

void setup() {
  Serial.begin(SERIAL_BAUDRATE);
  ads1115.begin();
  pinMode(ECG_PIN, INPUT);
}

void loop() {
  // read ECG sample and add it to the buffer
  int ecgSample = ads1115.readADC_SingleEnded(ECG_PIN);
  ecgSamples[ecgIndex] = ecgSample;
  ecgIndex++;
  if (ecgIndex == ECG_SAMPLES) {
    ecgIndex = 0;
    // calculate heart rate every time the buffer is filled
    unsigned long currentTime = millis();
    if (currentTime - lastCalcTime > 1000) {
      int hr = calculateHeartRate(ecgSamples, ECG_SAMPLES);
      Serial.println(hr);
      lastCalcTime = currentTime;
    }
  }
}

int calculateHeartRate(int* ecgSamples, int numSamples) {
  // calculate average heart rate over the last ECG_SAMPLES samples
  int peakCount = 0;
  bool isPeak = false;
  int sumRR = 0;
  for (int i = 1; i < numSamples; i++) {
    if (ecgSamples[i] > ecgSamples[i - 1] && ecgSamples[i] > ecgSamples[i + 1]) {
      if (!isPeak) {
        isPeak = true;
        peakCount++;
        if (peakCount >= 2) {
          int rrInterval = i - 1;
          sumRR += rrInterval;
        }
      }
    } else {
      isPeak = false;
    }
  }
  int avgRR = sumRR / (peakCount - 1);
  int hr = 60000 / avgRR;
  return hr;
}
