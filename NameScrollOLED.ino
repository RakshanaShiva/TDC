#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#define OLED_ADDR 0x3C
Adafruit_SSD1306 display(128, 64, &Wire, 1);
String message = "Good Morning";
int x, minX;
void setup()
{
  display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR);
  display.clearDisplay();
  display.setTextColor(WHITE);
  display.setTextSize(2);
  display.setTextWrap(false); 
  x = display.width(); 
  minX = -12* message.length(); 
  minX = -12* message1.length();
}
void loop()
{
  display.clearDisplay();
  display.setCursor(x, 30); 
  display.println(message);
  display.println(message1);
  display.display();
  x = x - 1; 
  if (x < minX) {
    x = display.width(); 
  }
}
