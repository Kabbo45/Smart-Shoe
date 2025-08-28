#include <Wire.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_ADXL345_U.h>

Adafruit_ADXL345_Unified accel = Adafruit_ADXL345_Unified(12345);

float acceleration[3]; // Store the x, y, and z acceleration values
float prevAcceleration[3] = {0}; // Store the previous x, y, and z acceleration values
float stepThreshold = 10.0; // Adjust this value to set the sensitivity of the step detection
int steps = 0; // Keep track of the number of steps taken

void setup() {
  Serial.begin(115200);
  while (!Serial) { ; } // Wait for serial console to open
  Serial.println("ADXL345 test");

  // Initialize the ADXL345 accelerometer
  if(!accel.begin())
  {
    Serial.println("Could not find a valid ADXL345 sensor, check wiring!");
    while (1);
  }
  
  // Set the range of the accelerometer to +/- 16g
  accel.setRange(ADXL345_RANGE_16_G);
}

void loop() {
  // Read the acceleration values from the ADXL345 accelerometer
  sensors_event_t event;
  accel.getEvent(&event);
  acceleration[0] = event.acceleration.x;
  acceleration[1] = event.acceleration.y;
  acceleration[2] = event.acceleration.z;

  // Calculate the difference in acceleration between this reading and the previous reading
  float deltaAcceleration[3];
  for (int i = 0; i < 3; i++) {
    deltaAcceleration[i] = acceleration[i] - prevAcceleration[i];
  }

  // Check if the magnitude of the change in acceleration exceeds the step threshold
  float deltaMagnitudeSquared = deltaAcceleration[0]*deltaAcceleration[0] + deltaAcceleration[1]*deltaAcceleration[1] + deltaAcceleration[2]*deltaAcceleration[2];
  if (deltaMagnitudeSquared > stepThreshold*stepThreshold) {
    steps++;
    Serial.println("Step detected!");
    Serial.print("Steps taken: ");
    Serial.println(steps);
  }

  // Update the previous acceleration values
  for (int i = 0; i < 3; i++) {
    prevAcceleration[i] = acceleration[i];
  }

  delay(100); // Wait 100ms before taking another reading
}
