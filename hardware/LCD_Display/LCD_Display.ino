#include <Wire.h>
#include <LiquidCrystal_I2C.h>

#define TRIG_PIN 5
#define ECHO_PIN 18

const float BIN_HEIGHT = 40.0;

// Common I2C address: 0x27
LiquidCrystal_I2C lcd(0x27, 16, 2);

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

  Wire.begin(21, 22);

  lcd.init();
  lcd.backlight();

  lcd.setCursor(0, 0);
  lcd.print("SMART WASTE BIN");

  lcd.setCursor(0, 1);
  lcd.print("System Starting");

  delay(2000);
  lcd.clear();
}

void loop() {
  float distance = getDistance();

  lcd.clear();

  if (distance < 0) {
    lcd.setCursor(0, 0);
    lcd.print("Sensor Error");

    lcd.setCursor(0, 1);
    lcd.print("Check Wiring");
  } else {
    float fillLevel =
      ((BIN_HEIGHT - distance) / BIN_HEIGHT) * 100.0;

    fillLevel = constrain(fillLevel, 0.0, 100.0);

    lcd.setCursor(0, 0);
    lcd.print("Fill: ");
    lcd.print(fillLevel, 0);
    lcd.print("%");

    lcd.setCursor(0, 1);

    if (fillLevel >= 80) {
      lcd.print("Status: FULL");
    } else if (fillLevel >= 50) {
      lcd.print("Status: MEDIUM");
    } else {
      lcd.print("Status: NORMAL");
    }

    Serial.print("Distance: ");
    Serial.print(distance);
    Serial.println(" cm");

    Serial.print("Fill Level: ");
    Serial.print(fillLevel);
    Serial.println("%");
  }

  delay(2000);
}