
int LED = 13;     // LED connected to pin 13
int LED1 = 14;    // LED connected to pin 9

char in = '0';    // Initializing the character to "0"

void setup() {
  Serial.begin(9600);  // Start serial communication at 9600 baud rate
  pinMode(LED, OUTPUT);  // Set pin 13 as output for LED
  pinMode(LED1, OUTPUT);  // Set pin 14 as output for LED
}

void loop() {
  if (Serial.available() > 0) {  // Check if data is available to read from Serial Monitor
    in = Serial.read();  // Read the incoming character
  }

  if (in == 'a') {  // If the character is 'a'
    digitalWrite(LED, HIGH);  // Turn on LED connected to pin 13
    Serial.println("LED 13 IS ON");
    delay(3000);
    digitalWrite(LED, LOW);  // Turn off LED after 3 seconds
    delay(1000);  // Wait for 1 second before next command
  }

  if (in == 'b') {  // If the character is 'b'
    digitalWrite(LED1, HIGH);  // Turn on LED connected to pin 14
    Serial.println("LED 14 IS ON");
    delay(3000);
    digitalWrite(LED1, LOW);  // Turn off LED after 3 seconds
    delay(1000);  // Wait for 1 second before next command
  }

  if (in == '0') {  // If the character is '0'
    digitalWrite(LED, LOW);  // Turn off LED connected to pin 13
    digitalWrite(LED1, LOW);  // Turn off LED connected to pin 14
    Serial.println("BOTH LEDS ARE OFF");
  }

  // Optionally, you can reset 'in' to '0' after every command so it only reacts once per input
   in = '0'; // Uncomment this line to reset after each command
}
