const int EN1 = 5;
const int IN1 = 3;
const int IN2 = 4;

void setup() {
  pinMode(EN1, OUTPUT); // velocità
  pinMode(IN1, OUTPUT); // direzione
  pinMode(IN2, OUTPUT); // direzione
}

void avanti(int velocita) {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  analogWrite(EN1, velocita);
}

void indietro(int velocita) {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  analogWrite(EN1, velocita);
}

void stopMotore() {
  analogWrite(EN1, 0);
}

void loop() {
  avanti(180);
  delay(2000);
  stopMotore();
  delay(500);
  indietro(180);
  delay(2000);
  stopMotore();
  delay(500);
}