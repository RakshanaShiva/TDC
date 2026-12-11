const int buzzerPin = 18; // GPIO 18

// Musical note frequencies (in Hz)
#define NOTE_E4  330
#define NOTE_G4  392
#define NOTE_A4  440
#define NOTE_AS4 466
#define NOTE_C5  523
#define NOTE_D5  587
#define NOTE_E5  659
#define NOTE_F5  698

// Pirates of the Caribbean melody (0 = rest/pause)
int melody[] = {
  NOTE_E4, NOTE_G4, NOTE_A4, NOTE_A4, 0,
  NOTE_A4, NOTE_AS4, NOTE_C5, NOTE_C5, 0,
  NOTE_C5, NOTE_D5, NOTE_AS4, NOTE_AS4, 0,
  NOTE_A4, NOTE_G4, NOTE_A4, 0,

  NOTE_E4, NOTE_G4, NOTE_A4, NOTE_A4, 0,
  NOTE_A4, NOTE_AS4, NOTE_C5, NOTE_C5, 0,
  NOTE_C5, NOTE_D5, NOTE_AS4, NOTE_AS4, 0,
  NOTE_A4, NOTE_G4, NOTE_A4, 0,

  NOTE_E4, NOTE_G4, NOTE_A4, NOTE_A4, 0,
  NOTE_A4, NOTE_C5, NOTE_D5, NOTE_D5, 0,
  NOTE_D5, NOTE_E5, NOTE_F5, NOTE_F5, 0,
  NOTE_E5, NOTE_D5, NOTE_E5, NOTE_A4, 0,

  NOTE_A4, NOTE_AS4, NOTE_C5, NOTE_C5, 0,
  NOTE_D5, NOTE_E5, NOTE_A4, 0,
  NOTE_A4, NOTE_C5, NOTE_AS4, NOTE_AS4, 0,
  NOTE_C5, NOTE_A4, NOTE_AS4, 0
};

// Note durations in milliseconds
int noteDurations[] = {
  125, 125, 250, 125, 125,
  125, 125, 250, 125, 125,
  125, 125, 250, 125, 125,
  125, 125, 375, 125,

  125, 125, 250, 125, 125,
  125, 125, 250, 125, 125,
  125, 125, 250, 125, 125,
  125, 125, 375, 125,

  125, 125, 250, 125, 125,
  125, 125, 250, 125, 125,
  125, 125, 250, 125, 125,
  125, 125, 125, 250, 125,

  125, 125, 250, 125, 125,
  250, 125, 250, 125,
  125, 125, 250, 125, 125,
  125, 125, 375, 125
};

void setup() {
  pinMode(buzzerPin, OUTPUT);
}

void loop() {
  int totalNotes = sizeof(melody) / sizeof(melody[0]);

  for (int i = 0; i < totalNotes; i++) {
    int duration = noteDurations[i];
    
    if (melody[i] != 0) {
      tone(buzzerPin, melody[i], duration);
    }
    
    delay(duration * 1.15);
    noTone(buzzerPin);
  }

  // Wait 2 seconds before repeating
  delay(2000); 
}
