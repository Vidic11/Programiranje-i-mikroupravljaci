// Blok 1

#define TipkaloPovecanje 2
#define TipkaloSTOP 3
#define ZelenaLED 10
#define ZutaLED 11
#define CrvenaLED 9


// Blok 2

byte stanjeTipkaloPovecanje;
byte stanjeTipkaloSTOP;
byte zadnjeStanjePovecanje = HIGH;
byte rezimRada = 0;
byte prethodniRezim = 255;


// Blok 3

void setup() {

  Serial.begin(9600);

  pinMode(ZelenaLED, OUTPUT);
  pinMode(CrvenaLED, OUTPUT);
  pinMode(ZutaLED, OUTPUT);

  pinMode(TipkaloPovecanje, INPUT_PULLUP);
  pinMode(TipkaloSTOP, INPUT_PULLUP);

  analogWrite(ZelenaLED, 0);
  analogWrite(ZutaLED, 0);
  analogWrite(CrvenaLED, 0);

}


// Blok 4

void loop() {

  stanjeTipkaloPovecanje = digitalRead(TipkaloPovecanje);
  stanjeTipkaloSTOP = digitalRead(TipkaloSTOP);

  if (stanjeTipkaloSTOP == LOW) {
    rezimRada = 0;
  }

  if (stanjeTipkaloPovecanje == LOW && zadnjeStanjePovecanje == HIGH) {

    rezimRada = (rezimRada + 1) % 4;

    delay(250);
  }

  zadnjeStanjePovecanje = stanjeTipkaloPovecanje;
  if (Serial.available() > 0) {
    char naredba = Serial.read();

    if (naredba >= '0' && naredba <= '3') {
      rezimRada = naredba - '0';
    }
  }

  if (rezimRada != prethodniRezim) {

    switch (rezimRada) {

      case 0:

        analogWrite(ZelenaLED, 0);
        analogWrite(ZutaLED, 0);
        analogWrite(CrvenaLED, 0);
        Serial.println("Rezim 0: ISKLJUCENO");
        break;

      case 1:

        analogWrite(ZelenaLED, 64);
        analogWrite(ZutaLED, 0);
        analogWrite(CrvenaLED, 0);
        Serial.println("Rezim 1: EKO RAD (25 % PWM)");
        break;

      case 2:

        analogWrite(ZelenaLED, 0);
        analogWrite(ZutaLED, 128);
        analogWrite(CrvenaLED, 0);
        Serial.println("Rezim 2: POJACANI RAD (50 % PWM)");
        break;

      case 3:

        analogWrite(ZelenaLED, 0);
        analogWrite(ZutaLED, 0);
        analogWrite(CrvenaLED, 255);
        Serial.println("Rezim 3: MAKSIMALNO OPTERECENJE (100 % PWM)");
        break;

      default:

        analogWrite(ZelenaLED, 0);
        analogWrite(ZutaLED, 0);
        analogWrite(CrvenaLED, 0);
        Serial.println("Greska: Nepoznat rezim!");
        break;
    }
    prethodniRezim = rezimRada;
  }
  delay(50);
}
