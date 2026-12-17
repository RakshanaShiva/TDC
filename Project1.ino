
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// OLED settings
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1

Adafruit_SSD1306 display(
  SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET
);

// Sensor pins
const int soilPin = A0;
const int rainPin = A1;
const int tempPin = A2;
const int relayPin = 7;

// Calibration values
// Update these after measuring soil in your setup
const int soilDry = 1023;
const int soilWet = 950;

// Rain sensor threshold
const int rainThreshold = 500;

// Moisture control
const int pumpOnLevel = 30;
const int pumpOffLevel = 45;

// Pump safety
const unsigned long maxPumpTime = 10000UL;

// Relay is active LOW
bool pumpOn = false;
bool safetyLock = false;

unsigned long pumpStartTime = 0;
unsigned long totalPumpTime = 0;

int wateringSessions = 0;
int currentPage = 0;

unsigned long lastPageChange = 0;
unsigned long lastDisplayUpdate = 0;

// Read average sensor value
int readAverage(int pin) {
  long total = 0;

  for (int i = 0; i < 10; i++) {
    total += analogRead(pin);
    delay(5);
  }

  return total / 10;
}

// Pump control
void setPump(bool state) {
  if (state == pumpOn) return;

  if (state) {
    pumpOn = true;
    pumpStartTime = millis();
    wateringSessions++;
    digitalWrite(relayPin, LOW);
  } 
  else {
    if (pumpOn) {
      totalPumpTime += millis() - pumpStartTime;
    }

    pumpOn = false;
    digitalWrite(relayPin, HIGH);
  }
}

// OLED header
void drawHeader() {
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);

  display.setCursor(29, 2);
  display.println("AQUAROOT");

  display.drawLine(0, 13, 127, 13, SSD1306_WHITE);
}

// Page 1: Sensor dashboard
void showDashboard(int moisture, int rain,
                   float temperature, bool raining) {

  drawHeader();

  display.setCursor(5, 19);
  display.print("MOISTURE");

  display.setCursor(82, 19);
  display.print(moisture);
  display.print("%");

  display.setCursor(5, 30);
  display.print("RAIN");

  display.setCursor(82, 30);
  display.print(raining ? "DETECTED" : "NO RAIN");

  display.setCursor(5, 41);
  display.print("TEMP");

  display.setCursor(82, 41);
  display.print(temperature, 1);
  display.print(" C");

  display.drawLine(0, 53, 127, 53, SSD1306_WHITE);

  display.setCursor(12, 56);

  if (pumpOn)
    display.print("PUMP: ON");
  else
    display.print("PUMP: OFF");

  display.display();
}

// Page 2: Plant health
void showPlantHealth(int moisture, bool raining) {

  drawHeader();

  display.setCursor(5, 21);
  display.print("PLANT STATUS");

  display.setCursor(5, 37);

  if (raining)
    display.print("RAIN PROTECTION");
  else if (moisture < pumpOnLevel)
    display.print("NEEDS WATER");
  else if (moisture < pumpOffLevel)
    display.print("MOISTURE LOW");
  else
    display.print("HEALTHY");

  display.setCursor(5, 55);
  display.print("AUTO MODE");

  display.display();
}

// Page 3: Watering information
void showWateringInfo() {

  drawHeader();

  display.setCursor(5, 21);
  display.print("WATERING SESSIONS:");

  display.setCursor(105, 21);
  display.print(wateringSessions);

  unsigned long seconds = totalPumpTime / 1000;

  if (pumpOn) {
    seconds += (millis() - pumpStartTime) / 1000;
  }

  display.setCursor(5, 39);
  display.print("PUMP TIME:");

  display.setCursor(78, 39);
  display.print(seconds);
  display.print(" sec");

  display.setCursor(5, 55);
  display.print(safetyLock ? "SAFETY LOCK" : "SYSTEM READY");

  display.display();
}

void setup() {

  Serial.begin(9600);

  pinMode(relayPin, OUTPUT);

  // Pump OFF during startup
  digitalWrite(relayPin, HIGH);

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("OLED NOT FOUND");
    while (true);
  }

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);
  display.setCursor(25, 25);
  display.println("AQUAROOT");
  display.setCursor(20, 40);
  display.println("SYSTEM STARTING");
  display.display();

  delay(1500);
}

void loop() {

  unsigned long now = millis();

  // Read sensors
  int soilRaw = readAverage(soilPin);
  int rainRaw = readAverage(rainPin);
  int tempRaw = readAverage(tempPin);

  // Convert soil reading to percentage
  int moisture = map(
    soilRaw, soilDry, soilWet, 0, 100
  );

  moisture = constrain(moisture, 0, 100);

  // Rain detection
  bool raining = (rainRaw < rainThreshold);

  // LM35 temperature calculation
  float voltage = tempRaw * (5.0 / 1023.0);
  float temperature = voltage * 100.0;

  // Basic sensor fault detection
  bool sensorFault = (soilRaw <= 2 || tempRaw <= 2);

  // Release safety lock when soil is sufficiently moist
  if (moisture >= pumpOffLevel) {
    safetyLock = false;
  }

  // Automatic watering logic
  if (sensorFault || raining || safetyLock) {

    setPump(false);

  } 
  else {

    if (!pumpOn && moisture < pumpOnLevel) {
      setPump(true);
    }

    if (pumpOn && moisture >= pumpOffLevel) {
      setPump(false);
    }
  }

  // Maximum pump runtime protection
  if (pumpOn && now - pumpStartTime >= maxPumpTime) {

    setPump(false);
    safetyLock = true;
  }

  // Serial monitor
  Serial.print("Soil: ");
  Serial.print(soilRaw);

  Serial.print(" | Moisture: ");
  Serial.print(moisture);

  Serial.print("% | Rain: ");
  Serial.print(rainRaw);

  Serial.print(" | Temp: ");
  Serial.print(temperature);

  Serial.print(" C | Pump: ");
  Serial.println(pumpOn ? "ON" : "OFF");

  // Change OLED page every 3 seconds
  if (now - lastPageChange >= 3000) {
    currentPage = (currentPage + 1) % 3;
    lastPageChange = now;
  }

  // Refresh OLED every 500 ms
  if (now - lastDisplayUpdate >= 500) {

    display.clearDisplay();

    if (currentPage == 0) {
      showDashboard(moisture, rainRaw,
                    temperature, raining);
    }
    else if (currentPage == 1) {
      showPlantHealth(moisture, raining);
    }
    else {
      showWateringInfo();
    }

    lastDisplayUpdate = now;
  }

  delay(100);
}
