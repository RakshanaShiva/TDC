const int moistureSensorPin = 27;  // Pin where the sensor's analog output is connected
// Define threshold values for moisture level (adjust based on your needs)
const int dryThreshold = 600;     // Dry soil threshold (higher values indicate drier soil)
const int wetThreshold = 400;     // Wet soil threshold (lower values indicate wetter soil)
void setup() {
  // Start the serial communication for debugging
  Serial.begin(9600);
}
void loop() {
  // Read the analog value from the soil moisture sensor
  int moistureLevel = analogRead(moistureSensorPin);
  // Print the moisture level for debugging
  Serial.print("Moisture Level: ");
  Serial.println(moistureLevel);
  // Check the moisture level and print corresponding range
  if (moistureLevel > dryThreshold) {
    // Soil is dry
    Serial.println("Soil is dry!");
  } else if (moistureLevel < wetThreshold) {
    // Soil is wet
    Serial.println("Soil is wet!");
  } else {
    // Soil moisture is in an acceptable range
    Serial.println("Soil moisture is in acceptable range.");
  }
  // Wait for a short time before the next reading
  delay(1000);
}
