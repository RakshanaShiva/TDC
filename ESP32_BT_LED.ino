#include "BluetoothSerial.h"

BluetoothSerial SerialBT;

// Change LED pin if needed
#define LED_PIN 2   // Most ESP32 boards have built-in LED on GPIO 2

void setup() {
  Serial.begin(115200);

  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  SerialBT.begin("Sara");   // Bluetooth name
  Serial.println("Bluetooth Ready to Pair");
}

void loop() {

  // ---------- RECEIVE FROM BLUETOOTH ----------
  if (SerialBT.available()) {
    char received = SerialBT.read();

    Serial.print("Received: ");
    Serial.println(received);

    // ---------- LED CONTROL ----------
    if (received == '1') {
      digitalWrite(LED_PIN, HIGH);
      Serial.println("LED ON");
    }

    else if (received == '0') {
      digitalWrite(LED_PIN, LOW);
      Serial.println("LED OFF");
    }
  }

  // ---------- SEND FROM SERIAL MONITOR ----------
  if (Serial.available()) {
    char data = Serial.read();
    SerialBT.write(data);

    Serial.print("Sent to BT: ");
    Serial.println(data);
  }
}
