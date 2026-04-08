#include "DHT.h"

#define DHTPIN 2
#define DHTTYPE DHT11

DHT dht(DHTPIN, DHTTYPE);

void setup() {
  Serial.begin(9600);
  dht.begin();
  Serial.println("DHT11 pronto!");
}

void loop() {
  float temperatura = dht.readTemperature();
  float umidita     = dht.readHumidity();

  if (isnan(temperatura) || isnan(umidita)) {
    Serial.println("Errore lettura sensore!");
    return;
  }

  Serial.print("Temperatura: ");
  Serial.print(temperatura);
  Serial.print(" °C  |  Umidità: ");
  Serial.print(umidita);
  Serial.println(" %");

  delay(1000);
}