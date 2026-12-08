#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#define OLED_ADDR 0x3C
#define IRpin 4
const int MAX_SEATS = 5;  
int seatCount = 0;        
int lastStatus = HIGH;    
Adafruit_SSD1306 display(128, 64, &Wire, -1);
const unsigned char my_image [] PROGMEM = {
  0x07, 0xe0, 0x18, 0x18, 0x20, 0x04, 0x40, 0x02, 
  0x4c, 0x32, 0x8c, 0x31, 0x80, 0x01, 0x80, 0x01, 
  0x80, 0x01, 0x90, 0x09, 0x88, 0x11, 0x47, 0xe2, 
  0x40, 0x02, 0x20, 0x04, 0x18, 0x18, 0x07, 0xe0
};
void updateDisplay() {
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  if (seatCount <= MAX_SEATS) {
    display.drawBitmap(56, 8, my_image, 16, 16, SSD1306_WHITE);
    display.setTextSize(1);
    display.setCursor(16, 36);
    display.print("Seats: ");
    display.print(seatCount);
    display.print("/");
    display.print(MAX_SEATS);
  } else {
    display.setTextSize(2);
    display.setCursor(34, 16);
    display.println("SEATS");
    display.setCursor(40, 38);
    display.println("FULL!");
  }
  display.display();
}
void setup() {
  pinMode(IRpin, INPUT);
  Serial.begin(9600);
  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR)) {
    for (;;);
  }
  updateDisplay(); 
}
void loop() {
  bool IRstatus = digitalRead(IRpin);
  if (IRstatus == LOW && lastStatus == HIGH) {
    if (seatCount <= MAX_SEATS) {
      seatCount++;
    }
    Serial.print("Seat Count: ");
    Serial.println(seatCount);
    updateDisplay();
    delay(300); 
  }
  lastStatus = IRstatus;
  delay(50);
}
