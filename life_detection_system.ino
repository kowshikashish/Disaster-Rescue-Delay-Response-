/*
 * ============================================================
 *  HACKERZ CIT - Disaster Rescue Life Detection System
 *  (ESP32 - No Resistors Demo Version)
 * ============================================================
 *
 *  DESCRIPTION:
 *  This system detects possible human life in disaster zones
 *  using sensor fusion:
 *    - PIR (motion detection)
 *    - MQ-135 (air quality / CO2 presence)
 *    - DHT11 (temperature & humidity)
 *
 *  Detection Logic:
 *    LIFE DETECTED if at least 2 out of 3 sensors are triggered
 *
 * ============================================================
 *  PIN CONNECTIONS
 * ============================================================
 *
 *  DHT11:
 *    VCC  -> 3.3V
 *    DATA -> GPIO 4
 *    GND  -> GND
 *
 *  MQ-135:
 *    VCC  -> 5V
 *    GND  -> GND
 *    AOUT -> GPIO 35
 *
 *  PIR:
 *    VCC -> 5V
 *    GND -> GND
 *    OUT -> GPIO 13
 *
 *  LED:
 *    + -> GPIO 2
 *    - -> GND
 *
 * ============================================================
 *  LIBRARY REQUIRED:
 *  - DHT sensor library by Adafruit
 * ============================================================
 */

#include <DHT.h>

// ---------------- PIN DEFINITIONS ----------------
#define DHT_PIN    4
#define MQ135_PIN  35
#define PIR_PIN    13
#define LED_PIN    2

// ---------------- SENSOR SETUP -------------------
DHT dht(DHT_PIN, DHT11);

// ---------------- PARAMETERS ---------------------
#define MQ135_THRESHOLD   400
#define TEMP_OFFSET       2.0

// ---------------- GLOBAL VARIABLES ---------------
float baselineTemp = 28.0;
int scanCount = 0;

// ---------------- LED BLINK FUNCTION -------------
void blinkLED(int times, int ms) {
  for (int i = 0; i < times; i++) {
    digitalWrite(LED_PIN, HIGH);
    delay(ms);
    digitalWrite(LED_PIN, LOW);
    delay(ms);
  }
}

// ---------------- PIR FILTER FUNCTION ------------
bool readPIR() {
  int count = 0;
  for (int i = 0; i < 3; i++) {
    if (digitalRead(PIR_PIN)) count++;
    delay(50);
  }
  return (count >= 2);
}

// ---------------- SETUP --------------------------
void setup() {
  Serial.begin(115200);
  delay(500);

  pinMode(PIR_PIN, INPUT_PULLDOWN);
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);
  pinMode(DHT_PIN, INPUT_PULLUP);

  dht.begin();

  Serial.println("=========================================");
  Serial.println(" HACKERZ CIT - Life Detection System ");
  Serial.println("=========================================");

  // PIR warm-up
  Serial.println("[PIR] Warming up... 30 seconds");
  for (int i = 30; i > 0; i--) {
    Serial.printf(" %2d sec remaining...\r", i);
    delay(1000);
  }
  Serial.println("\n[PIR] Ready!");

  // MQ-135 warm-up
  Serial.println("[MQ-135] Warming up...");
  for (int i = 30; i > 0; i--) {
    Serial.printf(" %2d sec remaining...\r", i);
    blinkLED(1, 200);
    delay(800);
  }
  Serial.println("\n[MQ-135] Ready!");

  // DHT baseline
  delay(2000);
  float t = dht.readTemperature();

  if (!isnan(t)) {
    baselineTemp = t;
    Serial.printf("[DHT11] Baseline Temperature: %.1f C\n", baselineTemp);
  } else {
    Serial.println("[DHT11] Error reading temperature!");
  }

  Serial.println("\n[SYSTEM] Initialization Complete\n");
  blinkLED(3, 200);
}

// ---------------- MAIN LOOP ----------------------
void loop() {
  scanCount++;
  Serial.printf("\n--- Scan #%d ---\n", scanCount);

  // -------- PIR --------
  bool pirMotion = readPIR();
  Serial.printf("[PIR] %s\n", pirMotion ? "MOTION DETECTED" : "Clear");

  // -------- MQ-135 --------
  int mq135Val = analogRead(MQ135_PIN);
  bool co2High = (mq135Val > MQ135_THRESHOLD);
  Serial.printf("[MQ-135] Value: %d -> %s\n",
                mq135Val,
                co2High ? "HIGH CO2" : "Normal");

  // -------- DHT11 --------
  float temp = dht.readTemperature();
  float humidity = dht.readHumidity();
  bool heatSig = false;

  if (!isnan(temp) && !isnan(humidity)) {
    heatSig = (temp > (baselineTemp + TEMP_OFFSET));
    Serial.printf("[DHT11] Temp: %.1fC | Humidity: %.0f%% -> %s\n",
                  temp,
                  humidity,
                  heatSig ? "HEAT SIGNATURE" : "Normal");
  } else {
    Serial.println("[DHT11] Sensor error!");
  }

  // -------- SENSOR FUSION --------
  int hits = 0;
  if (pirMotion) hits++;
  if (co2High) hits++;
  if (heatSig) hits++;

  bool lifeDetected = (hits >= 2);

  // -------- OUTPUT --------
  Serial.println("------------------------------");
  Serial.printf("Motion : %s\n", pirMotion ? "YES" : "NO");
  Serial.printf("CO2    : %s\n", co2High ? "YES" : "NO");
  Serial.printf("Heat   : %s\n", heatSig ? "YES" : "NO");
  Serial.printf("Score  : %d/3\n", hits);

  if (lifeDetected) {
    Serial.println("\n*** LIFE DETECTED ***");
    Serial.println(">>> ALERT RESCUE TEAM <<<\n");
    digitalWrite(LED_PIN, HIGH);
  } else {
    Serial.println("No life detected. Scanning...");
    digitalWrite(LED_PIN, LOW);
    blinkLED(1, 60);
  }

  Serial.println("------------------------------");

  delay(lifeDetected ? 800 : 2000);
}
