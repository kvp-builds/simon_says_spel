const int ledjes[] = {
  4, 5, 6, 7  // geel, groen, rood, blauw
};

void setup() {
  for (int count = 0; count <= 3; count++) {
    pinMode(ledjes[count], OUTPUT);
    digitalWrite(ledjes[count], HIGH);
  }
}

void loop() {
}
