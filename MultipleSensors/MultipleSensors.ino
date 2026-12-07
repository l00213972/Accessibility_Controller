const int trigPins[] = {2, 4, 6, 8};
const int echoPins[] = {3, 5, 7, 9};

const int sensorCount = 4;

float distances[sensorCount];

void setup() {
  Serial.begin(9600);

  for (int i = 0; i < sensorCount; i++) {
    pinMode(trigPins[i], OUTPUT);
    pinMode(echoPins[i], INPUT);

    digitalWrite(trigPins[i], LOW);
  }

  Serial.println("================================");
  Serial.println("     ULTRASONIC SENSOR SYSTEM");
  Serial.println("================================");
}

float readSensor(int sensor) {
  // Send ultrasonic pulse
  digitalWrite(trigPins[sensor], LOW);
  delayMicroseconds(2);

  digitalWrite(trigPins[sensor], HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPins[sensor], LOW);

  // Read echo (25ms timeout)
  long duration = pulseIn(echoPins[sensor], HIGH, 25000);

  if (duration == 0) {
    return -1;
  }

  return duration * 0.0343 / 2;
}

void loop() {

  // Read sensors individually
  for (int i = 0; i < sensorCount; i++) {
    distances[i] = readSensor(i);

    // Prevent interference between sensors
    delay(60);
  }

  // Print organised readings
  Serial.println();
  Serial.println("-------- DISTANCE READINGS --------");

  for (int i = 0; i < sensorCount; i++) {

    Serial.print("Sensor ");
    Serial.print(i + 1);
    Serial.print(" : ");

    if (distances[i] < 0) {
      Serial.println("No echo");
    } else {
      Serial.print(distances[i], 1);
      Serial.println(" cm");
    }
  }

  Serial.println("-----------------------------------");

  // Wait before next update
  delay(1000);
}