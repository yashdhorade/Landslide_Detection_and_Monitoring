// ----- IoT Based Landslide Detection with Blynk + Email Alerts -----
// Components: ESP8266, SW-420 Vibration Sensor, Soil Moisture Sensor, Buzzer

#define BLYNK_TEMPLATE_ID "TMPL3uHVN0aue"
#define BLYNK_TEMPLATE_NAME "Landslide Detection"
#define BLYNK_AUTH_TOKEN "JAp7NUTS0BPsBQhg2L_E2br5-Vy_LydG"

#include <ESP8266WiFi.h>
#include <BlynkSimpleEsp8266.h>

// WiFi credentials
char ssid[] = "Redmi10";
char pass[] = "123456789";

// Pin configuration
#define SOIL_PIN A0        // Soil moisture sensor connected to A0
#define VIBRATION_PIN D5   // SW-420 vibration sensor DO -> D5
#define BUZZER_PIN D6      // Buzzer connected to D6

// Sensor values
int soilMoistureValue = 0;
int vibrationValue = 0;

// Event rate limiting
unsigned long lastEventTime = 0;     // last alert timestamp
unsigned long eventInterval = 10000; // minimum 10 sec between alerts

void setup() {
  Serial.begin(9600);

  pinMode(VIBRATION_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);

  // Connect to Blynk Cloud
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);
  Serial.println("🌍 Landslide Monitoring System Initialized...");
}

void loop() {
  Blynk.run(); // Run Blynk tasks

  // Read sensor values
  soilMoistureValue = analogRead(SOIL_PIN);
  vibrationValue = digitalRead(VIBRATION_PIN);
  // Read raw soil moisture sensor value
  soilMoistureValue = analogRead(SOIL_PIN);

  // Convert raw value (1024 = dry, 200 = wet) into percentage (0–100%)
  int moisturePercent = map(soilMoistureValue, 1024, 300, 0, 100);
  moisturePercent = constrain(moisturePercent, 0, 100);


  

  // Send to Blynk dashboard
  Blynk.virtualWrite(V1, moisturePercent);
  Blynk.virtualWrite(V2, vibrationValue);

  // Debug logs
  Serial.print("Soil Moisture: ");
  Serial.print(soilMoistureValue);
  Serial.print(" | Vibration: ");
  Serial.println(vibrationValue);

  unsigned long currentTime = millis();

  // --- ALERT CONDITIONS ---

  // Case 1: Vibration only
  if (vibrationValue == HIGH && currentTime - lastEventTime > eventInterval) {
    Serial.println("⚠️ Vibration Detected! ⚠️ Landslide Condition Detected! Buzzer ON");
    buzzerAlert(1000);
    Blynk.logEvent("vibration_alert", "Vibration detected! Possible landslide.");
    lastEventTime = currentTime;
  }

  // Case 2: Soil moisture low
  if (soilMoistureValue < 800 && currentTime - lastEventTime > eventInterval) {
    Serial.println("⚠️ Soil Moisture Low! ⚠️ Landslide Condition Detected! Buzzer ON");
    buzzerAlert(1000);
    Blynk.logEvent("soilmoisture_alert", "Soil moisture dropping. Landslide risk.");
    lastEventTime = currentTime;
  }

  // Case 3: High landslide risk (both conditions)
  if (soilMoistureValue < 600 && vibrationValue == HIGH ) {
    Serial.println("🚨 HIGH Landslide Risk! ⚠️ Landslide Condition Detected! Buzzer ON");
    buzzerAlert(2000);
    Blynk.logEvent("vibration_soil_alert", "HIGH chance of landslide! Immediate action required!");
    lastEventTime = currentTime;
  }

  delay(1000); // stability
}

// --- FUNCTIONS ---

// Buzzer control
void buzzerAlert(int duration) {
  digitalWrite(BUZZER_PIN, HIGH);
  delay(duration);
  digitalWrite(BUZZER_PIN, LOW);
  Serial.println("🔇 Buzzer OFF after alert.");
}
