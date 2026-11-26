const byte buttonPins[] = {2, 3, 4, 5, 6, 7, 8};

const byte ledPins[] = {9, 11, 12, 13, A0, A1, A2};

const byte buzzerPin = 10;

const int notes[] = {
  262, 
  294, 
  330, 
  349, 
  392, 
  440, 
  494  
};

const byte numberOfNotes = 7;

int currentNote = -1;


void setup() {

  pinMode(buzzerPin, OUTPUT);

  for (byte i = 0; i < numberOfNotes; i++) {
    pinMode(buttonPins[i], INPUT_PULLUP);
    pinMode(ledPins[i], OUTPUT);
  }
}


void loop() {

  int pressedButton = -1;


  for (byte i = 0; i < numberOfNotes; i++) {

    if (digitalRead(buttonPins[i]) == LOW) {
      pressedButton = i;
      break;
    }
  }


  for (byte i = 0; i < numberOfNotes; i++) {
    digitalWrite(ledPins[i], LOW);
  }


  if (pressedButton != -1) {

    digitalWrite(ledPins[pressedButton], HIGH);

    if (currentNote != pressedButton) {
      tone(buzzerPin, notes[pressedButton]);
      currentNote = pressedButton;
    }

  }

  else {

    noTone(buzzerPin);
    currentNote = -1;

  }
}
