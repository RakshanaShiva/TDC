const int potPin = 34;     // Analog Input Pin (GPIO 34 - Input only, best for ADC)
const int ledPin = 2;      // Built-in LED or External LED on GPIO 2

void setup() {
  Serial.begin(115200);    // ESP32 standard baud rate
  pinMode(ledPin, OUTPUT);
}

void loop() {
  // ESP32 ADC 12-bit (0 to 4095 read pannum)
  int potValue = analogRead(potPin);              
  
  // 0-4095 value-ah 0-255 PWM brightness-ah mathum
  int brightness = map(potValue, 0, 4095, 0, 255); 

  analogWrite(ledPin, brightness);                

  Serial.print("Pot Value: 5");
  Serial.print(potValue);
  Serial.print("  Brightness: 100 ");
  Serial.println(brightness);

  delay(50);
}
