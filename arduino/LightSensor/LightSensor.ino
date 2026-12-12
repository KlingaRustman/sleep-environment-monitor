#include <DHT.h>

// Sleep Environment Monitor
// Sensors and RGB LED configuration

const int lightPin = A0;
const int dhtPin = 2;

const int redPin = 9;
const int greenPin = 10;
const int bluePin = 11;

DHT dht(dhtPin, DHT11);

// Measurement interval of two seconds
unsigned long previousMillis = 0;
const unsigned long interval = 2000;

// Initialise sensors and LED
void setup() {
  Serial.begin(9600);
  dht.begin();

  pinMode(redPin, OUTPUT);
  pinMode(greenPin, OUTPUT);
  pinMode(bluePin, OUTPUT);
}

// Control RGB LED colours
void setColor(int red, int green, int blue) {
  analogWrite(redPin, red);
  analogWrite(greenPin, green);
  analogWrite(bluePin, blue);
}

// Convert raw light reading to percentage
float convertLight(int light) {
  return (light / 1023.0) * 100;
}

// Evaluate environmental conditions
void assessEnvironment(float temperature,
                       float humidity,
                       int light) {

  // Blue indicates sensor error
  if (isnan(temperature) || isnan(humidity)) {
    setColor(0, 0, 30);
    return;
  }

  // Red indicates poor conditions
  if (temperature < 15 || temperature >= 25 ||
      humidity < 30 || humidity >= 70 ||
      light >= 500) {

    setColor(40, 0, 0);
  }

  // Yellow indicates acceptable conditions
  else if (temperature < 17 || temperature >= 21 ||
           humidity < 40 || humidity >= 60 ||
           light >= 100) {

    setColor(40, 25, 0);
  }

  // Green indicates target conditions
  else {
    setColor(0, 40, 0);
  }
}

// Send measurements to Node-RED
void sendSensorData(int light,
                    float lightPercent,
                    float temperature,
                    float humidity) {

  Serial.print("{\"light\":");
  Serial.print(light);

  Serial.print(",\"lightPercent\":");
  Serial.print(lightPercent, 1);

  Serial.print(",\"temperature\":");

  if (isnan(temperature)) {
    Serial.print("null");
  } else {
    Serial.print(temperature, 1);
  }

  Serial.print(",\"humidity\":");

  if (isnan(humidity)) {
    Serial.print("null");
  } else {
    Serial.print(humidity, 1);
  }

  Serial.println("}");
}

// Main program
void loop() {

  unsigned long currentMillis = millis();

  if (currentMillis - previousMillis >= interval) {

    previousMillis = currentMillis;

    // Read sensors
    int light = analogRead(lightPin);
    float temperature = dht.readTemperature();
    float humidity = dht.readHumidity();

    // Convert light value
    float lightPercent = convertLight(light);

    // Update RGB LED
    assessEnvironment(temperature, humidity, light);

    // Transmit data
    sendSensorData(light, lightPercent,
                   temperature, humidity);
  }
}