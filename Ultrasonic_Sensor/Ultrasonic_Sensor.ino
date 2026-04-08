// Sensore ultrasonico HC-SR04
const int TRIG_PIN = 9;
const int ECHO_PIN = 10;

void setup() {
  Serial.begin(9600);          // Apre comunicazione seriale con il PC a 9600 bit/s
  pinMode(TRIG_PIN, OUTPUT);  // L'output dell'Arduino passa attraverso il pin TRIG
  pinMode(ECHO_PIN, INPUT); // L'input dell'Arduino passa attraverso il pin ECHO
}

void loop() {
  // Manda impulso
  digitalWrite(TRIG_PIN, LOW); 
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  // Misura il tempo di ritorno (in microsecondi)
  long durata = pulseIn(ECHO_PIN, HIGH); 

  // Converti in cm: velocità suono = 343 m/s
  float distanza_cm = durata * 0.034 / 2;

  Serial.print("Distanza: ");
  Serial.print(distanza_cm);
  Serial.println(" cm");

  delay(200);
}