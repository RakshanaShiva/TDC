#define RAIN_SENSOR_PIN 34 // GPIO pin for rain sensor
#define LED_PIN 2  
const int rainThreshold = 2500;
int rainValue = 0;
void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
} 
void loop(){
  rainValue = analogRead(RAIN_SENSOR_PIN);
  Serial.println("Rain Analog Value:");
  Serial.println(rainValue);
  if(rainValue < rainThreshold) {
    Serial.println("Rain detected! Turning on LED.");
    digitalWrite(LED_PIN, HIGH);
  }
  else
  {
    Serial.println("No rain. Turning off LED.");
    digitalWrite(LED_PIN, LOW);
  }
  delay(1000);
}



  
