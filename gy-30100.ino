#include <FirebaseESP8266.h>
#include <Wire.h>
#include <ESP8266WiFi.h>
const char* ssid = "GOKU 3";
const char* password = "dimunakikorbi";
#define FIREBASE_HOST "temp-b139b-default-rtdb.firebaseio.com"
#define FIREBASE_AUTH "pTmq0D2e7dLvHXY8YccgZrBHLohHENBq8vxHYsMM"

FirebaseData firebaseData;

const int GY30100_ADDRESS = 0x44; // GY-30100 I2C address
const byte READ_COMMAND = 0x03; // Read command for GY-30100
const int MEASURE_INTERVAL = 5000; // Measurement interval in milliseconds

unsigned long lastMeasureTime = 0;

void setup() {
  Serial.begin(115200);
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    Serial.print(".");
    delay(500);
  }
  Serial.println("");
  Serial.println("WiFi connected");
  Wire.begin();
  Firebase.begin(FIREBASE_HOST, FIREBASE_AUTH);
}

void loop() {
  if (millis() - lastMeasureTime > MEASURE_INTERVAL) {
    lastMeasureTime = millis();

    float bpm = readBPM();
    float o2 = readO2();

    Serial.print("BPM: ");
    Serial.println(bpm);
    Serial.print("O2: ");
    Serial.println(o2);

    sendToFirebase(bpm, o2);
  }

  delay(1000);
}

float readBPM() {
  Wire.beginTransmission(GY30100_ADDRESS);
  Wire.write(READ_COMMAND);
  Wire.endTransmission(false);
  Wire.requestFrom(GY30100_ADDRESS, 2);
  byte msb = Wire.read();
  byte lsb = Wire.read();
  int raw = (msb << 8) | lsb;
  return (60000.0 / raw);
}

float readO2() {
  Wire.beginTransmission(GY30100_ADDRESS);
  Wire.write(READ_COMMAND);
  Wire.endTransmission(false);
  Wire.requestFrom(GY30100_ADDRESS, 4);
  byte msb = Wire.read();
  byte lsb = Wire.read();
  byte fraction = Wire.read();
  byte checksum = Wire.read();
  if ((byte)(msb + lsb + fraction) == checksum) {
    int raw = (msb << 8) | lsb;
    return (raw / 100.0);
  } else {
    return -1;
  }
}

void sendToFirebase(float bpm, float o2) {
  Firebase.pushFloat(firebaseData, "/bpm", bpm);
  Firebase.pushFloat(firebaseData, "/o2", o2);
  
  //if (firebaseData.dataAvailable()) {
  //  Serial.println(firebaseData.payload());
  //} else if (firebaseData.error()) {
  //  Serial.println(firebaseData.errorReason());
  //}
}
