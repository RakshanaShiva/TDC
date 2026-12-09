#include <ESP32Servo.h>

Servo myServo;
const int servoPin = 13;  // PWM support panra GPIO pin (GPIO 13, 18, 19, 21)

void setup() {
  Serial.begin(115200);
  
  // 50Hz standard servo frequency
  myServo.setPeriodHertz(50); 
  
  // Pin attach pannum (min pulse 500us, max pulse 2400us)
  myServo.attach(servoPin, 500, 2400); 
}

void loop() {
  // 0 degree-la irundhu 180 degree-ku pogum
  for (int pos = 0; pos <= 180; pos += 1) {
    myServo.write(pos);
    delay(15); // Speed control
  }
  
  delay(500);

  // 180 degree-la irundhu thirumba 0 degree-ku varum
  for (int pos = 180; pos >= 0; pos -= 1) {
    myServo.write(pos);
    delay(15);
  }
  
  delay(500);
}
