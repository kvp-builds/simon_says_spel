const int ledjes[] = {
  4, 5, 6, 7  // geel, groen, rood, blauw
};

const int buttons[] = {
  A1, A2, A3, A4  // geel, groen, rood, blauw
};

const int start_knop = 2;
const int stop_knop = 3;

const int LED = 13;

enum STATES {
  WACHTEN,
  START,
  STOP,
  LAAT_ZIEN,
  SPELER_DRUKT,
  HERINNERING,
  CHECK,
  MUZIEK
};

static STATES state = WACHTEN;


void setup() {
  Serial.begin(9600);
  for (int count = 0; count <= 3; count++) {  // count bestaat alleen binnen deze lus, als de lus klaar is, dan is ook count weg
    pinMode(ledjes[count], OUTPUT);
    digitalWrite(ledjes[count], LOW);
    pinMode(buttons[count], INPUT_PULLUP);
  }
  pinMode(start_knop, INPUT_PULLUP);
  pinMode(stop_knop, INPUT_PULLUP);
  pinMode(LED, OUTPUT);

  gaNaar(WACHTEN);
}

void loop() {
  for (int count = 0; count <= 3; count++) {
    if (digitalRead(buttons[count]) == LOW) {
      digitalWrite(ledjes[count], HIGH);
    } else {
      digitalWrite(ledjes[count], LOW);
    }
  }
  if (digitalRead(start_knop) == LOW || digitalRead(stop_knop) == LOW) {  // start of stop ingedrukt, dan LED aan
    digitalWrite(LED, HIGH);
  } else {
    digitalWrite(LED, LOW);
  }

  switch (state) {
    case WACHTEN:
      break;
    case START:
      break;
    case STOP:
      break;
    case LAAT_ZIEN:
      break;
    case SPELER_DRUKT:
      break;
    case HERINNERING:
      break;
    case CHECK:
      break;
    case MUZIEK:
      break;
  }
}

void gaNaar(STATES volgende) {
  state = volgende;
  Serial.println(state);
}
