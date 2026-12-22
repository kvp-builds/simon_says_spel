const int ledjes[] = {
  4, 5, 6, 7  // geel, groen, rood, blauw
};

const int buttons[] = {
  A1, A2, A3, A4  // geel, groen, rood, blauw
};

const int start = 2;
const int stop = 3;

const int LED = 13;

void setup() {
  for (int count = 0; count <= 3; count++) {  // count bestaat alleen binnen deze lus, als de lus klaar is, dan is ook count weg
    pinMode(ledjes[count], OUTPUT);
    digitalWrite(ledjes[count], LOW);
    pinMode(buttons[count], INPUT_PULLUP);
  }
  pinMode(start, INPUT_PULLUP);
  pinMode(stop, INPUT_PULLUP);
  pinMode(LED, OUTPUT);
}

void loop() {
  for (int count = 0; count <= 3; count++) {
    if (digitalRead(buttons[count]) == LOW) {
      digitalWrite(ledjes[count], HIGH);
    } else {
      digitalWrite(ledjes[count], LOW);
    }
  }
  if (digitalRead(start) == LOW || digitalRead(stop) == LOW) {  // start of stop ingedrukt, dan LED aan
    digitalWrite(LED, HIGH);
  } else {
    digitalWrite(LED, LOW);
  }
}
