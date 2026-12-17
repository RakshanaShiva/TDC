
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1

Adafruit_SSD1306 display(
  SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET
);

// SENSOR PINS
const int soilPin = A0;
const int rainPin = A1;
const int tempPin = A2;
const int relayPin = 7;

// CALIBRATION (TEMPORARY)
const int soilDry = 800;
const int soilWet = 350;
const int rainThreshold = 987;

// MOISTURE CONTROL
const int soilOnThreshold = 30;
const int soilOffThreshold = 45;

// PUMP SAFETY
const unsigned long maxPumpTime = 10000;

bool pumpState = false;
bool safetyLock = false;

unsigned long pumpStartedAt = 0;
unsigned long lastAnimation = 0;

int animationFrame = 0;

// AVERAGE SENSOR READING
int readAverage(int pin) {
  long total = 0;

  for (int i = 0; i < 5; i++) {
    total += analogRead(pin);
    delay(5);
  }

  return total / 5;
}

// PUMP OFF
void pumpOff() {
  pumpState = false;
  digitalWrite(relayPin, HIGH);
}

// DRAW PLANT
void drawPlant() {
  // Pot
  display.drawLine(45, 49, 82, 49, WHITE);
  display.drawLine(49, 50, 53, 61, WHITE);
  display.drawLine(78, 50, 74, 61, WHITE);
  display.drawLine(53, 61, 74, 61, WHITE);

  // Stem
  display.drawLine(64, 49, 64, 25, WHITE);

  // Leaves
  display.drawLine(64, 37, 49, 29, WHITE);
  display.drawLine(49, 29, 45, 23, WHITE);
  display.drawLine(49, 29, 57, 29, WHITE);

  display.drawLine(64, 32, 78, 24, WHITE);
  display.drawLine(78, 24, 83, 18, WHITE);
  display.drawLine(78, 24, 70, 24, WHITE);

  // Top leaf
  display.drawLine(64, 25, 58, 16, WHITE);
  display.drawLine(58, 16, 64, 11, WHITE);
  display.drawLine(64, 11, 70, 16, WHITE);
  display.drawLine(70, 16, 64, 25, WHITE);
}

// WATER DROPS ANIMATION
void drawWaterDrops() {
  int y1 = 17 + (animationFrame % 3) * 5;
  int y2 = 25 + ((animationFrame + 1) % 3) * 5;

  display.drawPixel(35, y1, WHITE);
  display.drawPixel(92, y2, WHITE);
  display.drawPixel(101, y1 + 5, WHITE);
}

// RAIN ANIMATION
void drawRain() {
  int shift = animationFrame % 4;

  for (int x = 15; x < 115; x += 15) {
    display.drawLine(x, 25 + shift, x - 3, 32 + shift, WHITE);
  }
}

// STARTUP
void setup() {
  digitalWrite(relayPin, HIGH);
  pinMode(relayPin, OUTPUT);
  pumpOff();

  Serial.begin(9600);

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    while (true);
  }

  display.clearDisplay();
  display.setTextColor(WHITE);
  display.setTextSize(1);
  display.setCursor(30, 20);
  display.println("AQUAROOT");
  display.setCursor(24, 38);
  display.println("SMART PLANT");
  display.display();

  delay(1500);
}

// MAIN LOOP
void loop() {

  int soilRaw = readAverage(soilPin);
  int rainRaw = readAverage(rainPin);
  int tempRaw = readAverage(tempPin);

  int moisture = map(
    soilRaw, soilDry, soilWet, 0, 100
  );

  moisture = constrain(moisture, 0, 100);

  bool raining = rainRaw < rainThreshold;

  float voltage = tempRaw * (5.0 / 1023.0);
  float temperature = voltage * 100.0;

  // RESET SAFETY LOCK
  if (moisture > soilOffThreshold) {
    safetyLock = false;
  }

  // WATERING LOGIC
  if (raining || safetyLock) {
    pumpOff();
  }
  else if (moisture < soilOnThreshold) {
    if (!pumpState) {
      pumpState = true;
      pumpStartedAt = millis();
    }
  }
  else if (moisture > soilOffThreshold) {
    pumpOff();
  }

  // PUMP TIME LIMIT
  if (pumpState &&
      millis() - pumpStartedAt >= maxPumpTime) {
    pumpOff();
    safetyLock = true;
  }

  digitalWrite(relayPin, pumpState ? LOW : HIGH);

  // ANIMATION FRAME
  if (millis() - lastAnimation >= 250) {
    lastAnimation = millis();
    animationFrame++;
  }

  // OLED DISPLAY
  display.clearDisplay();

  display.setTextSize(1);
  display.setCursor(34, 0);
  display.println("AQUAROOT");

  display.drawLine(0, 11, 127, 11, WHITE);

  display.setCursor(3, 15);
  display.print("MOISTURE:");
  display.print(moisture);
  display.print("%");

  display.setCursor(3, 25);
  display.print("TEMP:");
  display.print(temperature, 1);
  display.print(" C");

  if (raining) {

    display.setCursor(40, 39);
    display.println("RAINING");

    drawRain();

    display.setCursor(32, 54);
    display.println("PUMP OFF");

  }
  else if (safetyLock) {

    display.setCursor(25, 40);
    display.println("SAFETY STOP");

    display.setCursor(32, 54);
    display.println("PUMP OFF");

  }
  else if (pumpState) {

    drawPlant();
    drawWaterDrops();

    display.setCursor(27, 54);
    display.println("WATERING");

  }
  else {

    drawPlant();

    display.setCursor(28, 54);
    display.println("PUMP OFF");

  }

  display.display();

  // SERIAL MONITOR
  Serial.print("Soil: ");
  Serial.print(soilRaw);

  Serial.print(" Moisture: ");
  Serial.print(moisture);

  Serial.print("% Rain: ");
  Serial.print(rainRaw);

  Serial.print(" Temp: ");
  Serial.print(temperature);

  Serial.print(" Pump: ");
  Serial.println(pumpState ? "ON" : "OFF");

  delay(50);
}
