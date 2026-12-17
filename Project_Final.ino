
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// OLED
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

// Soil calibration
const int soilDry = 1023;
const int soilWet = 950;

// Rain threshold
const int rainThreshold = 500;

// Moisture levels
const int pumpOnLevel = 30;
const int pumpOffLevel = 45;

// Pump timing: minimum 3 minutes, maximum 5 minutes
const unsigned long minPumpTime = 3UL * 60UL * 1000UL;
const unsigned long maxPumpTime = 5UL * 60UL * 1000UL;

// Display timing
const unsigned long pageInterval = 7000;
const unsigned long displayInterval = 500;

// Relay active LOW
bool pumpOn = false;
bool safetyLock = false;

unsigned long pumpStartTime = 0;
unsigned long totalPumpTime = 0;

int wateringSessions = 0;
int currentPage = 0;

unsigned long lastPageChange = 0;
unsigned long lastDisplayUpdate = 0;

// Average sensor reading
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

// Page 1: Live monitor
void showLiveMonitor(
  int moisture,
  bool raining,
  float temperature
) {

  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);

  display.setCursor(34, 2);
  display.println("AQUAROOT");

  display.drawLine(0, 13, 127, 13, SSD1306_WHITE);

  display.setCursor(5, 19);
  display.print("MOISTURE");

  display.setCursor(85, 19);
  display.print(moisture);
  display.print("%");

  display.setCursor(5, 30);
  display.print("RAIN");

  display.setCursor(85, 30);
  display.print(raining ? "DETECTED" : "CLEAR");

  display.setCursor(5, 41);
  display.print("TEMP");

  display.setCursor(85, 41);
  display.print(temperature, 1);
  display.print(" C");

  display.drawLine(0, 53, 127, 53, SSD1306_WHITE);

  display.setCursor(5, 56);
  display.print("PUMP");

  display.setCursor(85, 56);
  display.print(pumpOn ? "ON" : "OFF");

  display.display();
}

// Page 2: Plant health
void showPlantHealth(
  int moisture,
  bool raining,
  bool sensorFault
) {

  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);

  display.setCursor(25, 2);
  display.println("PLANT HEALTH");

  display.drawLine(0, 13, 127, 13, SSD1306_WHITE);

  display.setCursor(5, 19);
  display.print("CONDITION");

  display.setCursor(76, 19);

  if (sensorFault)
    display.print("CHECK");
  else if (raining)
    display.print("RAIN");
  else if (moisture < pumpOnLevel)
    display.print("DRY");
  else if (moisture < pumpOffLevel)
    display.print("LOW");
  else
    display.print("HEALTHY");

  display.setCursor(5, 30);
  display.print("WATER");

  display.setCursor(76, 30);

  if (sensorFault)
    display.print("CHECK");
  else if (raining)
    display.print("PAUSED");
  else
    display.print(moisture < pumpOffLevel ? "REQUIRED" : "NOT NEEDED");

  display.setCursor(5, 41);
  display.print("MODE");

  display.setCursor(76, 41);
  display.print("AUTO");

  display.drawLine(0, 53, 127, 53, SSD1306_WHITE);

  display.setCursor(5, 56);
  display.print("SAFETY");

  display.setCursor(76, 56);

  if (safetyLock)
    display.print("LOCKED");
  else
    display.print("READY");

  display.display();
}

void setup() {

  Serial.begin(9600);

  pinMode(relayPin, OUTPUT);

  // Keep pump OFF during startup
  digitalWrite(relayPin, HIGH);

  if (!display.begin(
    SSD1306_SWITCHCAPVCC, 0x3C
  )) {
    Serial.println("OLED NOT FOUND");
    while (true);
  }

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);

  display.setCursor(30, 23);
  display.println("AQUAROOT");

  display.setCursor(25, 39);
  display.println("SYSTEM READY");

  display.display();

  delay(1500);
}

void loop() {

  unsigned long now = millis();

  // Read sensors
  int soilRaw = readAverage(soilPin);
  int rainRaw = readAverage(rainPin);
  int tempRaw = readAverage(tempPin);

  // Soil moisture percentage
  int moisture = map(
    soilRaw,
    soilDry,
    soilWet,
    0,
    100
  );

  moisture = constrain(moisture, 0, 100);

  // Rain detection
  bool raining = (rainRaw < rainThreshold);

  // LM35 temperature
  float voltage = tempRaw * (5.0 / 1023.0);
  float temperature = voltage * 100.0;

  // Basic sensor fault check
  bool sensorFault = (
    soilRaw <= 2 ||
    tempRaw <= 2 ||
    tempRaw >= 1021
  );

  // Reset safety lock after soil moisture recovers
  if (moisture >= pumpOffLevel) {
    safetyLock = false;
  }

  // Emergency protection
  if (sensorFault || raining) {
    setPump(false);
  }

  // Automatic watering
  else if (!safetyLock) {

    if (!pumpOn && moisture < pumpOnLevel) {
      setPump(true);
    }

    if (pumpOn) {

      unsigned long runTime = now - pumpStartTime;

      // Stop after minimum 3 minutes
      // if moisture has reached the OFF level
      if (
        runTime >= minPumpTime &&
        moisture >= pumpOffLevel
      ) {
        setPump(false);
      }

      // Maximum 5 minutes protection
      if (
        pumpOn &&
        runTime >= maxPumpTime
      ) {
        setPump(false);
        safetyLock = true;
      }
    }
  }

  // Serial monitor
  Serial.print("Soil: ");
  Serial.print(soilRaw);

  Serial.print(" | Moisture: ");
  Serial.print(moisture);
  Serial.print("%");

  Serial.print(" | Rain: ");
  Serial.print(rainRaw);

  Serial.print(" | Temp: ");
  Serial.print(temperature, 1);

  Serial.print(" C | Pump: ");
  Serial.println(pumpOn ? "ON" : "OFF");

  // Switch between 2 OLED pages every 7 seconds
  if (now - lastPageChange >= pageInterval) {

    currentPage = (currentPage + 1) % 2;
    lastPageChange = now;
  }

  // OLED refresh
  if (now - lastDisplayUpdate >= displayInterval) {

    display.clearDisplay();

    if (currentPage == 0) {
      showLiveMonitor(
        moisture,
        raining,
        temperature
      );
    }
    else {
      showPlantHealth(
        moisture,
        raining,
        sensorFault
      );
    }

    lastDisplayUpdate = now;
  }

  delay(100);
}
