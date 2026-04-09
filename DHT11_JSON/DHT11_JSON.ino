#include "DHT.h"
#include <ArduinoJson.h>

#define DHTPIN 2
#define DHTTYPE DHT11

DHT dht(DHTPIN, DHTTYPE);

void setup() {
  Serial.begin(9600);
  dht.begin();
}

void loop() {
  float temp = dht.readTemperature();
  float hum  = dht.readHumidity();

  if (isnan(temp) || isnan(hum)) return;

  StaticJsonDocument<64> doc;
  doc["temp"] = temp;
  doc["hum"]  = hum;

  serializeJson(doc, Serial);
  Serial.println();  // newline = fine messaggio

  delay(1000);
}