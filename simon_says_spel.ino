unsigned long tijdStart = 0;

const int ledjes[] = {
  4, 5, 6, 7  // geel, groen, rood, blauw
};

const int buttons[] = {
  A1, A2, A3, A4  // geel, groen, rood, blauw
};

const int nummer[] = {
  0,1,2,3, // lvl1
  3,2,1,0, // lvl2
  0,0,1,1, // lvl3
  3,3,2,2 // lvl4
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

  int level = 1;
  int level_start = (level - 1) * 4; // telt de noten uit de array, elk level heeft 4 noten, maar elke keer met een ander startpunt
  Serial.println(level_start);
  for(int count = 0; count <= 3; count++){
  Serial.println(nummer[level_start + count]); // begint met tellen bij het startpunt van het lvl en telt dan steeds 4 noten per level
  }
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
  if (digitalRead(stop_knop) == LOW && state != WACHTEN && state != START && state != STOP) {  // als de stop_knop ingedrukt wordt en je staat niet in WACHTEN/START/STOP ga dan naar STOP
    gaNaar(STOP);
  }
  switch (state) {
    case WACHTEN:
      if (digitalRead(start_knop) == LOW) {
        gaNaar(START);
      }
      break;
    case START:
      if (digitalRead(start_knop) == HIGH && millis() - tijdStart >= 50) {  // als start_knop los is gelaten en er is minimaal 50ms verstreken, dan pas naar state LAAT_ZIEN
        gaNaar(LAAT_ZIEN);
      }
      break;
    case STOP:
      if (digitalRead(stop_knop) == HIGH && millis() - tijdStart >= 50) {
        gaNaar(WACHTEN);
      }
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
  tijdStart = millis();  // tijdStart onthoudt wanneer je een state binnen stapt
  Serial.println(state);
}
