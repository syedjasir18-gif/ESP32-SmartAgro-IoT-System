#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <DHT.h>

// Pin Configuration
#define DHTPIN 15
#define DHTTYPE DHT22

#define SOIL_PIN 34
#define PUMP_PIN 18
#define BUZZER_PIN 19

// Sensor Objects
DHT dht(DHTPIN, DHTTYPE);
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Settings
int moistureThreshold = 40;

// Sensor Variables
int moisture = 0;
float temperature = 0;
float humidity = 0;

bool pumpStatus = false;

void setup() {

  Serial.begin(115200);

  dht.begin();

  lcd.init();
  lcd.backlight();

  pinMode(PUMP_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  digitalWrite(PUMP_PIN, LOW);
  digitalWrite(BUZZER_PIN, LOW);

  lcd.setCursor(0, 0);
  lcd.print("SMART AGRICULTURE");

  lcd.setCursor(0, 1);
  lcd.print("System Starting");

  delay(2000);
  lcd.clear();
}

void loop() {

  // Read Soil Moisture
  int soilValue = analogRead(SOIL_PIN);

  moisture = map(soilValue, 0, 4095, 0, 100);
  moisture = constrain(moisture, 0, 100);

  // Read Temperature and Humidity
  temperature = dht.readTemperature();
  humidity = dht.readHumidity();

  if (isnan(temperature) || isnan(humidity)) {
    Serial.println("DHT Sensor Error");
    delay(2000);
    return;
  }

  // Automatic Irrigation
  pumpStatus = moisture < moistureThreshold;

  digitalWrite(PUMP_PIN, pumpStatus ? HIGH : LOW);
  digitalWrite(BUZZER_PIN, pumpStatus ? HIGH : LOW);

  // PAGE 1: SOIL AND PUMP STATUS
  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print("SOIL: ");
  lcd.print(moisture);
  lcd.print("%");

  lcd.setCursor(0, 1);
  lcd.print("PUMP STATUS: ");
  lcd.print(pumpStatus ? "ON" : "OFF");

  delay(2000);

  // PAGE 2: TEMPERATURE AND HUMIDITY
  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print("TEMP: ");
  lcd.print(temperature, 1);
  lcd.print(" C");

  lcd.setCursor(0, 1);
  lcd.print("HUMIDITY: ");
  lcd.print(humidity, 0);
  lcd.print("%");

  delay(2000);

  // SERIAL MONITOR
  Serial.println("====================");

  Serial.print("Soil Moisture: ");
  Serial.print(moisture);
  Serial.println("%");

  Serial.print("Temperature: ");
  Serial.print(temperature);
  Serial.println(" C");

  Serial.print("Humidity: ");
  Serial.print(humidity);
  Serial.println("%");

  Serial.print("Pump Status: ");
  Serial.println(pumpStatus ? "ON" : "OFF");
}
