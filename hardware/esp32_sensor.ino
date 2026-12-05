#include <Servo.h>
#include <Wire.h>
#include <hd44780.h>
#include <hd44780ioClass/hd44780_I2Cexp.h>

const byte entryTrigPin = 7;
const byte entryEchoPin = 8;
const byte wetTrigPin = 2;
const byte wetEchoPin = 3;
const byte dryTrigPin = 4;
const byte dryEchoPin = 5;
const byte rainPin = A0;
const byte servoPin = 6;

// Angles from the sketch you pasted.
const int centerAngle = 40;
const int wetAngle = 95;
const int dryAngle = 0;
const int moistureThreshold = 500;

const float entryThresholdCm = 15.0f;
const float emptyDistanceCm = 20.0f;
const float fullDistanceCm = 3.0f;

Servo myServo;
hd44780_I2Cexp lcd;

bool lcdReady = false;
bool entryHandled = false;

void setupUltrasonic(byte trigPin, byte echoPin) {
  pinMode(trigPin, OUTPUT);
  digitalWrite(trigPin, LOW);
  pinMode(echoPin, INPUT);
}

float readDistanceCm(byte trigPin, byte echoPin) {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  unsigned long duration = pulseIn(echoPin, HIGH, 30000UL);

  if (duration == 0) {
    return -1.0f;
  }

  return duration * 0.0343f / 2.0f;
}

int readFillPercent(byte trigPin, byte echoPin) {
  float distanceCm = readDistanceCm(trigPin, echoPin);

  if (distanceCm < 0.0f) {
    return -1;
  }

  if (distanceCm <= fullDistanceCm) {
    return 100;
  }

  float fill = 100.0f * (emptyDistanceCm - distanceCm)
             / (emptyDistanceCm - fullDistanceCm);

  return (int)constrain(fill, 0.0f, 99.0f);
}

void printBinToSerial(const char* name, int fillPercent) {
  Serial.print(name);
  Serial.print(" bin: ");

  if (fillPercent < 0) {
    Serial.println("Level unavailable (no echo)");
    return;
  }

  Serial.print(fillPercent);
  Serial.print("% full");

  if (fillPercent == 100) {
    Serial.print("  WARNING: EMPTY THIS BIN");
  }

  Serial.println();
}

void printBinToLcd(byte row, const char* name, int fillPercent) {
  lcd.setCursor(0, row);
  lcd.print(name);
  lcd.print(": ");

  if (fillPercent < 0) {
    lcd.print("No echo");
    return;
  }

  lcd.print(fillPercent);
  lcd.print('%');

  if (fillPercent == 100) {
    lcd.print(" FULL!");
  }
}

void showStatus(const char* firstLine, const char* secondLine) {
  if (!lcdReady) {
    return;
  }

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print(firstLine);
  lcd.setCursor(0, 1);
  lcd.print(secondLine);
}

void reportStorageLevels() {
  int wetFill = readFillPercent(wetTrigPin, wetEchoPin);
  delay(70);  // Give echoes time to fade before triggering another sensor.
  int dryFill = readFillPercent(dryTrigPin, dryEchoPin);
  delay(70);  // Leave a gap before the next entry sensor reading.

  printBinToSerial("Wet", wetFill);
  printBinToSerial("Dry", dryFill);
  Serial.println();

  if (lcdReady) {
    lcd.clear();
    printBinToLcd(0, "Wet", wetFill);
    printBinToLcd(1, "Dry", dryFill);
  }
}

void setup() {
  Serial.begin(9600);

  setupUltrasonic(entryTrigPin, entryEchoPin);
  setupUltrasonic(wetTrigPin, wetEchoPin);
  setupUltrasonic(dryTrigPin, dryEchoPin);

  myServo.attach(servoPin);
  myServo.write(centerAngle);

  int lcdStatus = lcd.begin(16, 2);
  lcdReady = (lcdStatus == 0);

  if (lcdReady) {
    lcd.backlight();
  } else {
    Serial.print("LCD initialization failed. Status: ");
    Serial.println(lcdStatus);
  }

  delay(700);
  Serial.println("Initial storage levels:");
  reportStorageLevels();
}

void loop() {
  float entryDistanceCm = readDistanceCm(entryTrigPin, entryEchoPin);

  if (entryDistanceCm < 0.0f || entryDistanceCm >= entryThresholdCm) {
    entryHandled = false;
    delay(100);
    return;
  }

  if (entryHandled) {
    delay(100);
    return;
  }

  entryHandled = true;
  Serial.println("Object detected. Waiting 6 seconds...");
  showStatus("Object detected", "Waiting 6 sec");
  delay(6000);

  int rainValue = analogRead(rainPin);
  Serial.print("Rain value: ");
  Serial.println(rainValue);

  if (rainValue < moistureThreshold) {
    Serial.println("WET -> RIGHT");
    showStatus("Sorting WET", "Right bin");
    myServo.write(wetAngle);
  } else {
    Serial.println("DRY -> LEFT");
    showStatus("Sorting DRY", "Left bin");
    myServo.write(dryAngle);
  }

  delay(3000);
  myServo.write(centerAngle);
  delay(700);  // Let the flap return and the waste settle.

  Serial.println("Storage levels after entry:");
  reportStorageLevels();
}