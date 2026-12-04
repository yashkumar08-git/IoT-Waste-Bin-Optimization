#define GSM_RX 26
#define GSM_TX 27

void setup() {

  Serial.begin(115200);

  Serial2.begin(
    9600,
    SERIAL_8N1,
    GSM_RX,
    GSM_TX
  );

  Serial.println("SIM800L GSM Testing");
  delay(2000);

  sendCommand("AT");
  sendCommand("AT+CPIN?");
  sendCommand("AT+CSQ");
  sendCommand("AT+CREG?");
}

void loop() {

  while (Serial2.available()) {

    Serial.write(Serial2.read());

  }

  while (Serial.available()) {

    Serial2.write(Serial.read());

  }
}

void sendCommand(String command) {

  Serial.print("Sending: ");
  Serial.println(command);

  Serial2.println(command);

  delay(1500);

  while (Serial2.available()) {

    Serial.write(Serial2.read());

  }

  Serial.println();
}