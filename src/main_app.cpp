#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <DHT.h>

// -------------------- Pin Definitions --------------------
#define PIR_PIN        13
#define DHT_PIN        4
#define BUZZER_PIN     12
#define RED_LED_PIN    14
#define GREEN_LED_PIN  27

// -------------------- Sensor Config --------------------
#define DHTTYPE DHT22
DHT dht(DHT_PIN, DHTTYPE);

// LCD Address (usually 0x27 or 0x3F)
LiquidCrystal_I2C lcd(0x27, 16, 2);

// -------------------- Thresholds --------------------
const float TEMP_THRESHOLD = 35.0;   // Temperature alert threshold in °C

// -------------------- State Variables --------------------
bool motionDetected = false;
float temperature = 0;
float humidity = 0;

// -------------------- Function Prototypes --------------------
void displaySafeStatus();
void displayAlertStatus(String alertMsg);
void triggerAlarm();
void stopAlarm();
void readSensors();

void setup() {
  Serial.begin(115200);

  // Initialize pins
  pinMode(PIR_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(RED_LED_PIN, OUTPUT);
  pinMode(GREEN_LED_PIN, OUTPUT);

  // Start sensors
  dht.begin();

  // Initialize LCD
  lcd.init();
  lcd.backlight();

  // Welcome screen
  lcd.setCursor(0, 0);
  lcd.print("Smart Home Sys");
  lcd.setCursor(0, 1);
  lcd.print("Initializing...");
  
  Serial.println("Smart Home Security System Starting...");
  
  delay(2000);
  lcd.clear();
}

void loop() {
  readSensors();

  bool tempAlert = temperature > TEMP_THRESHOLD;

  // -------------------- Security Logic --------------------
  if (motionDetected || tempAlert) {
    triggerAlarm();

    if (motionDetected && tempAlert) {
      displayAlertStatus("Motion + Temp!");
      Serial.println("ALERT: Motion detected AND high temperature!");
    }
    else if (motionDetected) {
      displayAlertStatus("Motion Detected!");
      Serial.println("ALERT: Motion detected!");
    }
    else if (tempAlert) {
      displayAlertStatus("High Temp Alert!");
      Serial.println("ALERT: High temperature!");
    }
  } 
  else {
    stopAlarm();
    displaySafeStatus();
  }

  // -------------------- Serial Monitoring --------------------
  Serial.print("Temp: ");
  Serial.print(temperature);
  Serial.print(" °C | Humidity: ");
  Serial.print(humidity);
  Serial.print("% | Motion: ");
  Serial.println(motionDetected ? "YES" : "NO");

  delay(2000);
}

// ============================================================
// SENSOR READING
// ============================================================
void readSensors() {
  motionDetected = digitalRead(PIR_PIN);

  temperature = dht.readTemperature();
  humidity = dht.readHumidity();

  // Handle sensor read failure
  if (isnan(temperature) || isnan(humidity)) {
    Serial.println("Failed to read from DHT sensor!");
    temperature = 0;
    humidity = 0;
  }
}

// ============================================================
// SAFE DISPLAY
// ============================================================
void displaySafeStatus() {
  digitalWrite(GREEN_LED_PIN, HIGH);
  digitalWrite(RED_LED_PIN, LOW);

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Status: SAFE");

  lcd.setCursor(0, 1);
  lcd.print("T:");
  lcd.print(temperature, 1);
  lcd.print("C H:");
  lcd.print(humidity, 0);
  lcd.print("%");
}

// ============================================================
// ALERT DISPLAY
// ============================================================
void displayAlertStatus(String alertMsg) {
  digitalWrite(GREEN_LED_PIN, LOW);
  digitalWrite(RED_LED_PIN, HIGH);

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("!!! ALERT !!!");

  lcd.setCursor(0, 1);
  lcd.print(alertMsg);
}

// ============================================================
// ALARM
// ============================================================
void triggerAlarm() {
  tone(BUZZER_PIN, 1000); // 1kHz alarm
}

// ============================================================
// STOP ALARM
// ============================================================
void stopAlarm() {
  noTone(BUZZER_PIN);
}