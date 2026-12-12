#include <DHT.h>

// Define the temperature and humidity sensor
#define DHTPIN 2
#define DHTTYPE DHT11

DHT dht(DHTPIN, DHTTYPE);

void setup() {
  Serial.begin(9600);
  dht.begin();
  delay(2000);
}

void loop() {

  // Read light sensor
  int light = analogRead(A0);

  // Read temperature and humidity
  float temperature = dht.readTemperature();
  float humidity = dht.readHumidity();

  // Send light value
  Serial.print("{\"light\":");
  Serial.print(light);

  // Send temperature value
  Serial.print(",\"temperature\":");
  if (isnan(temperature)) {
    Serial.print("null");
  } else {
    Serial.print(temperature, 1);
  }

  // Send humidity value
  Serial.print(",\"humidity\":");
  if (isnan(humidity)) {
    Serial.print("null");
  } else {
    Serial.print(humidity, 1);
  }

  Serial.println("}");

  delay(2000);
}