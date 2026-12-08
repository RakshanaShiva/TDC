 
#include <Servo.h>
#define IRpin 3
Servo myservo;    
void setup() {
  pinMode(IRpin,INPUT);
  myservo.attach(9);  
  Serial.begin(9600);
}
void loop() {
    bool IRStatus=digitalRead(IRpin);
    if (IRStatus == LOW) {
    Serial.println("Obstacle Detected (0)");
    myservo.write(90);
    delay(1000);
  } else {
    Serial.println("No Obstacle (1)");
    myservo.write(0);                                 
  }
    delay(1500);                       
}
