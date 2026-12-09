// Define pin numbers
const int trigPin = 22;
const int echoPin = 23;

// Variables to store the duration and distance
long duration;
int distance;

void setup() {
  // Start the serial communication at 9600 baud rate
  Serial.begin(9600);
  
  // Set the trigPin as an output and echoPin as an input
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
}

void loop() {
  // Clear the trigPin by setting it LOW
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  // Send a 10 microsecond pulse to the trigPin to start the measurement
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  // Read the duration of the pulse from the echoPin
  duration = pulseIn(echoPin, HIGH);

  // Calculate the distance (speed of sound = 343 m/s, or 0.0343 cm/us)
  distance = duration * 0.0343 / 2;  // Distance in cm

  // Print the distance to the serial monitor
  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.println(" cm");

  // Wait for 500ms before taking the next measurement
  delay(500);
}
