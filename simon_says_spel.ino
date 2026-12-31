unsigned long tijdStart = 0;
int level = 1;
int noten_counter = 0;
unsigned long laatstGedrukt = 0;  // dit is ervoor om verder in de sketch de bounce van de knoppen weg te halen

int knopOnthouden[] = {  // zorgen dat er onthouden kan worden welke van de 4 knoppen ingedrukt is
  HIGH, HIGH, HIGH, HIGH
};

const int ledjes[] = {
  4, 5, 6, 7  // geel, groen, rood, blauw
};

const int buttons[] = {
  A1, A2, A3, A4  // geel, groen, rood, blauw
};

const int nummer[] = {
  0, 1, 2, 3,  // lvl1
  3, 2, 1, 0,  // lvl2
  0, 0, 1, 1,  // lvl3
  3, 3, 2, 2   // lvl4
};

const int start_knop = 2;
const int stop_knop = 3;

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

  gaNaar(WACHTEN);
}

void loop() {
  if (digitalRead(stop_knop) == LOW && state != WACHTEN && state != START && state != STOP) {  // als de stop_knop ingedrukt wordt en je staat niet in WACHTEN/START/STOP ga dan naar STOP
    for (int count = 0; count <= 3; count++) {                                                 // deze for-loop zorgt ervoor dat alle LEDjes uitgaan zodra je op de stop_knop drukt
      digitalWrite(ledjes[count], LOW);
    }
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
        level = 1;                                                          // na de 1e keer starten is het altijd lvl 1
        noten_counter = 0;                                                  // zorgen dat de array van de noten ook op lvl 1 begint
        gaNaar(LAAT_ZIEN);
      }
      break;
    case STOP:
      if (digitalRead(stop_knop) == HIGH && millis() - tijdStart >= 50) {
        gaNaar(WACHTEN);
      }
      break;
    case LAAT_ZIEN:
      {
        int beginpunt = (level - 1) * 4;  // beginpunt is nu een rekensom voor een plek in het rijtje van nummer[]
        int noot = nummer[beginpunt];
        if (millis() - tijdStart <= 500) {
          digitalWrite(ledjes[nummer[beginpunt + noten_counter]], HIGH);
        } else {
          digitalWrite(ledjes[nummer[beginpunt + noten_counter]], LOW);
        }
        if (millis() - tijdStart >= 550) {  // elk rondje gaat er +1 bij de noten_counter, hierdoor schuift beginpunt telkens een plaats op
          noten_counter += 1;
          tijdStart = millis();  // de stopwatch resetten na elke ronde
        }
        if (noten_counter == 4) {
          noten_counter = 0;  // na 4 rondes de counter weer op 0, voor andere levels
          gaNaar(SPELER_DRUKT);
        }
        break;
      }

    case SPELER_DRUKT:
      {
        if (millis() - laatstGedrukt >= 20) {
          for (int count = 0; count <= 3; count++) {
            int knopNu = digitalRead(buttons[count]);  
            if (knopNu == LOW && knopOnthouden[count] == HIGH) {
              Serial.println(count); 
            }
            knopOnthouden[count] = knopNu;
          }
          laatstGedrukt = millis();
        }
        break;
      }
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
