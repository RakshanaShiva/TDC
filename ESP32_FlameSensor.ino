// Define the pin numbers
const int flameSensorPin = 2;  // Pin connected to the digital output of the flame sensor
const int buzzerPin = 13;      // Pin connected to the buzzer
void setup() {
  // Start the serial communication for debugging
  Serial.begin(9600);
  // Set flame sensor pin as input
  pinMode(flameSensorPin, INPUT);
  // Set buzzer pin as output
  pinMode(buzzerPin, OUTPUT);
}
void loop() {
  // Read the value from the flame sensor
  int flameState = digitalRead(flameSensorPin);
  // Check if flame is detected
  if (flameState == HIGH) {
    // Flame is detected, turn on the buzzer
    digitalWrite(buzzerPin, HIGH);  // Activate the buzzer
    Serial.println("Flame detected! Buzzer ON");
  } else {
    // No flame detected, turn off the buzzer
    digitalWrite(buzzerPin, LOW);   // Deactivate the buzzer
    Serial.println("No flame detected! Buzzer OFF");
  }
  // Small delay for debouncing
  delay(100);
}
