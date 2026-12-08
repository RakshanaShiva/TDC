Sender code:
const int ledPin = 3;
void setup() {
  Serial.begin(9600);
}
void loop() {
  Serial.println("Hello from Sender!");
  delay(1000);
}

Reciever code:
void setup() {
  Serial.begin(9600);
}

void loop() {
  if (Serial.available() > 0) {
    String incoming = Serial.readStringUntil('\n');
    Serial.print("Received: ");
    Serial.println(incoming);
  }
}
