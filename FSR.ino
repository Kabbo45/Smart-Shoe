int fsrPin = A0;
const int NUM_WEIGHTS = 10;
const int fsrReadings[NUM_WEIGHTS] = {780, 809, 825, 839, 843, 851, 863, 868, 878, 888};
const int weights[NUM_WEIGHTS] = {30, 40, 50, 57, 60, 67, 75, 80, 90, 100};

void setup() {
  Serial.begin(9600);
}

void loop() {
  int fsrReading = analogRead(fsrPin);
  int closestWeight = 0;
  int minDistance = abs(fsrReading - fsrReadings[0]);
  for (int i = 1; i < NUM_WEIGHTS; i++) {
    int distance = abs(fsrReading - fsrReadings[i]);
    if (distance < minDistance) {
      closestWeight = i;
      minDistance = distance;
    }
  }
  float estimatedWeight = map(fsrReading, fsrReadings[closestWeight], fsrReadings[closestWeight+1], weights[closestWeight], weights[closestWeight+1]);
  Serial.print("FSR Reading: ");
  Serial.print(fsrReading);
  Serial.print("\tEstimated Weight: ");
  Serial.println(estimatedWeight);
  delay(5000);
}
