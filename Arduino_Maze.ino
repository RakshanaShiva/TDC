
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

Adafruit_SSD1306 display(
  SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1
);

#define PIR 2
#define IR 3
#define TOUCH 4
#define BUZZER 6

// Musical notes
int notes[] = {
  262, 294, 330, 392
};

int score = 0;
int level = 1;

int sequence[10];

int touchState = HIGH;
int irState = HIGH;

// OLED message
void showMessage(String a, String b) {
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(WHITE);

  display.setCursor(10, 15);
  display.println(a);

  display.setCursor(10, 35);
  display.println(b);

  display.display();
}

// Musical sound
void playNote(int n) {
  tone(BUZZER, notes[n], 350);
  delay(450);
  noTone(BUZZER);
}

// Wrong answer sound
void wrongSound() {
  tone(BUZZER, 150, 400);
  delay(450);
  noTone(BUZZER);
}

// Correct answer sound
void correctSound() {
  tone(BUZZER, 700, 150);
  delay(180);
  tone(BUZZER, 900, 200);
  delay(220);
  noTone(BUZZER);
}

// Generate random sequence
void generateSequence() {
  for (int i = 0; i < level + 1; i++) {
    sequence[i] = random(0, 4);
  }
}

// Play musical clue
void playSequence() {
  showMessage("LISTEN CAREFULLY", "Remember notes!");

  delay(1000);

  for (int i = 0; i < level + 1; i++) {
    playNote(sequence[i]);
    delay(250);
  }

  showMessage("YOUR TURN!", "Repeat the tune");
}

// Read sensor input
int getInput() {

  while (true) {

    if (digitalRead(TOUCH) == HIGH) {
      delay(150);

      if (digitalRead(TOUCH) == HIGH) {
        while (digitalRead(TOUCH) == HIGH);
        return 0; // LEFT
      }
    }

    if (digitalRead(IR) == LOW) {
      delay(150);

      if (digitalRead(IR) == LOW) {
        while (digitalRead(IR) == LOW);
        return 1; // RIGHT
      }
    }
  }
}

// Display score
void showScore() {

  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(WHITE);

  display.setCursor(10, 15);
  display.println("LEVEL: " + String(level));

  display.setCursor(10, 35);
  display.println("SCORE: " + String(score));

  display.display();
}

// Setup
void setup() {

  pinMode(PIR, INPUT);
  pinMode(IR, INPUT);
  pinMode(TOUCH, INPUT);

  pinMode(BUZZER, OUTPUT);

  Serial.begin(9600);

  randomSeed(analogRead(A0));

  if (!display.begin(
    SSD1306_SWITCHCAPVCC, 0x3C
  )) {
    while (true);
  }

  display.clearDisplay();
  display.display();

  showMessage("SOUND MAZE", "Initializing...");
  delay(1500);
}

// Main game
void loop() {

  showMessage("WELCOME!", "Waiting for player");

  // Wait for player
  while (digitalRead(PIR) == LOW) {
    delay(100);
  }

  showMessage("GAME START", "Get ready!");
  delay(1500);

  score = 0;

  for (level = 1; level <= 4; level++) {

    showScore();
    delay(1000);

    generateSequence();
    playSequence();

    bool correct = true;

    for (int i = 0; i < level + 1; i++) {

      int answer = getInput();

      if (answer != sequence[i] % 2) {
        correct = false;
        break;
      }

      playNote(sequence[i]);
    }

    if (correct) {

      score += level * 10;

      correctSound();

      showMessage("CORRECT!", "Next level!");
      delay(1500);

    } else {

      wrongSound();

      showMessage("WRONG!", "Try again!");

      delay(2000);

      level--;
    }
  }

  // Winning screen
  showMessage("MAZE ESCAPED!", "Congratulations!");

  delay(2500);

  showMessage("FINAL SCORE", String(score));

  delay(3000);
}
