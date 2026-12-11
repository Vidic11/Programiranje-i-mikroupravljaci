// Blok 1

#define PIN_ZELENA  10
#define PIN_ZUTA    11
#define PIN_CRVENA  12
#define PIN_TIPKALO_1 2
#define PIN_TIPKALO_2 3


// Blok 2

byte stanjeTipkalo1;
byte stanjeTipkalo2;


// Blok 3

void setup() {

  Serial.begin(9600);

  pinMode(PIN_ZELENA, OUTPUT);
  pinMode(PIN_ZUTA, OUTPUT);
  pinMode(PIN_CRVENA, OUTPUT);

  pinMode(PIN_TIPKALO_1, INPUT_PULLUP);
  pinMode(PIN_TIPKALO_2, INPUT_PULLUP);

  digitalWrite(PIN_ZELENA, LOW);
  digitalWrite(PIN_ZUTA, LOW);
  digitalWrite(PIN_CRVENA, LOW);
}


// Blok 4

void loop() {

  stanjeTipkalo1 = digitalRead(PIN_TIPKALO_1);
  stanjeTipkalo2 = digitalRead(PIN_TIPKALO_2);

  if (stanjeTipkalo1 == LOW && stanjeTipkalo2 == LOW) {

    digitalWrite(PIN_ZELENA, HIGH);
    digitalWrite(PIN_ZUTA, LOW);
    digitalWrite(PIN_CRVENA, LOW);
    Serial.println("STATUS: STROJ UKLJUCEN (Oba tipkala)");
  } 
  else if (stanjeTipkalo1 == LOW || stanjeTipkalo2 == LOW) {

    digitalWrite(PIN_ZELENA, LOW);
    digitalWrite(PIN_ZUTA, HIGH);
    digitalWrite(PIN_CRVENA, LOW);
    Serial.println("STATUS: UPOZORENJE (Samo jedno tipkalo)");
  } 
  else {

    digitalWrite(PIN_ZELENA, LOW);
    digitalWrite(PIN_ZUTA, LOW);
    digitalWrite(PIN_CRVENA, HIGH);
    Serial.println("STATUS: STROJ ISKLJUCEN (Cekanje)");
  }

  delay(250);
}