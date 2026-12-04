#include <TinyGPSPlus.h>

TinyGPSPlus gps;

#define GPS_RX 16
#define GPS_TX 17

void setup() {
  Serial.begin(115200);

  // ESP32 UART2
  Serial2.begin(9600, SERIAL_8N1, GPS_RX, GPS_TX);

  Serial.println("SMART WASTE MANAGEMENT");
  Serial.println("GPS Module Started");
  Serial.println("Waiting for GPS Signal...");
}

void loop() {
  while (Serial2.available() > 0) {
    gps.encode(Serial2.read());
  }

  if (gps.location.isUpdated()) {
    Serial.println("----------------------");

    Serial.print("Latitude: ");
    Serial.println(gps.location.lat(), 6);

    Serial.print("Longitude: ");
    Serial.println(gps.location.lng(), 6);

    Serial.print("Satellites: ");
    Serial.println(gps.satellites.value());

    Serial.print("Altitude: ");
    Serial.print(gps.altitude.meters());
    Serial.println(" m");

    Serial.println("----------------------");
  }

  if (millis() > 10000 && gps.charsProcessed() < 10) {
    Serial.println("GPS Not Detected. Check Wiring!");
  }

  delay(100);
}