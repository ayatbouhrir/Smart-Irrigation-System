#include "DHT.h"

#define SOIL_SENSOR_PIN 34     // AO du capteur de sol (analogique)
#define RAIN_SENSOR_PIN 23     // DO du capteur de pluie
#define RELAY_PIN 26           // IN du module relais (pompe)
#define DHT_PIN 4              // Broche de données du DHT22
#define DHT_TYPE DHT22

DHT dht(DHT_PIN, DHT_TYPE);

// Calibration du capteur de sol (à ajuster selon ton capteur)
int dryValue = 3000;  // sol très sec
int wetValue = 1300;  // sol très humide

int humidityThreshold = 40; // % minimum pour éviter d’arroser

void setup() {
  Serial.begin(115200);

  pinMode(RELAY_PIN, OUTPUT);
  pinMode(RAIN_SENSOR_PIN, INPUT);

  digitalWrite(RELAY_PIN, HIGH); // Pompe OFF au démarrage

  dht.begin();
}

void loop() {
  // Lecture sol
  int soilRaw = analogRead(SOIL_SENSOR_PIN);
  int soilHumidity = map(soilRaw, dryValue, wetValue, 0, 100);
  soilHumidity = constrain(soilHumidity, 0, 100);

  // Lecture pluie
  int isRaining = digitalRead(RAIN_SENSOR_PIN); // 0 = pluie, 1 = pas de pluie

  // Lecture DHT22
  float airHumidity = dht.readHumidity();
  float airTemp = dht.readTemperature();

  // Affichage
  Serial.println("=== Données capteurs ===");
  Serial.print("Humidité du sol : ");
  Serial.print(soilHumidity);
  Serial.println("%");

  Serial.print("Pluie détectée : ");
  Serial.println(isRaining == 0 ? "Oui" : "Non");

  Serial.print("Humidité de l’air : ");
  Serial.print(airHumidity);
  Serial.println("%");

  Serial.print("Température : ");
  Serial.print(airTemp);
  Serial.println("°C");

  // Conditions d’arrosage
  if (soilHumidity < humidityThreshold && isRaining == 1) {
    Serial.println("=> Arrosage activé !");
    digitalWrite(RELAY_PIN, LOW); // Pompe ON
  } else {
    Serial.println("=> Arrosage désactivé.");
    digitalWrite(RELAY_PIN, HIGH); // Pompe OFF
  }

  Serial.println("========================");
  delay(3000);
}