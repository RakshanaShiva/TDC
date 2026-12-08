#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#define OLED_ADDR 0x3C
const int touchPin = 3;
int lastState = -1;       
Adafruit_SSD1306 display(128, 64, &Wire, -1);
void setup() {
  pinMode(touchPin, INPUT);
  Serial.begin(9600);
  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR)) {
    for (;;); 
  }
  display.clearDisplay();
  display.display();
}
void loop() {
  int touchState = digitalRead(touchPin);
  if (touchState == HIGH) {
    Serial.println("TOUCHED");
    if (lastState != 1) {
      display.clearDisplay();
      display.setTextSize(2);
      display.setTextColor(SSD1306_WHITE);
      display.setCursor(22, 24);
      display.println("TOUCHED");
      display.display();
      lastState = 1;
    }
  } else {
    Serial.println("NOT TOUCHED");
    if (lastState != 0) {
      display.clearDisplay();
      display.setTextSize(1.5);
      display.setTextColor(SSD1306_WHITE);
      display.setCursor(22, 24);
      display.println("NOT TOUCHED");
      display.display();
      lastState = 0;
    }
  }
  delay(100);
}
