#define TRIG_PIN 5
#define ECHO_PIN 18

const float BIN_HEIGHT = 40.0;

float getDistance() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH, 30000);

  if (duration == 0) {
    return -1;
  }

  return duration * 0.0343 / 2;
}

void setup() {
  Serial.begin(115200);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  Serial.println("Smart Waste Management");
  Serial.println("Ultrasonic Sensor Started");
}

void loop() {
  float distance = getDistance();

  if (distance < 0) {
    Serial.println("Sensor Error");
  } else {
    float fillLevel =
      ((BIN_HEIGHT - distance) / BIN_HEIGHT) * 100.0;

    fillLevel = constrain(fillLevel, 0.0, 100.0);

    Serial.print("Distance: ");
    Serial.print(distance);
    Serial.println(" cm");

    Serial.print("Fill Level: ");
    Serial.print(fillLevel);
    Serial.println("%");

    if (fillLevel >= 80) {
      Serial.println("BIN FULL - COLLECT");
    } else if (fillLevel >= 50) {
      Serial.println("BIN HALF FULL");
    } else {
      Serial.println("BIN NORMAL");
    }
  }

  Serial.println("-------------------");
  delay(2000);
}