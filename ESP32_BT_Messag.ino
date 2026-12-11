#include "BluetoothSerial.h"

BluetoothSerial SerialBT;

void setup() {
  Serial.begin(115200);
  SerialBT.begin("Sara");   // Removed extra spaces around the device name
  Serial.println("Bluetooth Started");
  Serial.println("Connect using a Bluetooth Terminal app");
}

void loop() {
  // Receive message from Bluetooth and display on Serial Monitor
  if (SerialBT.available()) {
    String btMessage = SerialBT.readStringUntil('\n');
    btMessage.trim(); // Cleans up hidden carriage return (\r) characters
    
    Serial.print("Received from Phone: ");
    Serial.println(btMessage);

    // Send acknowledgment back to phone (kept inside the 'if' block)
    Serial.print("Sent to Phone: ");
    Serial.println("Message Received");
    SerialBT.println("ESP32 Received: " + btMessage);
  }

  // Send message from Serial Monitor to Bluetooth device
  if (Serial.available()) {
    String serialMessage = Serial.readStringUntil('\n');
    serialMessage.trim();
    
    SerialBT.println(serialMessage);
    Serial.print("Sent to Phone: ");
    Serial.println(serialMessage);
  }
}
