#if __has_include("project_config.h")
#include "project_config.h"
#else
#include "project_config.example.h"
#endif

#include <Arduino.h>
#include <WiFi.h>
#include <WiFiClient.h>
#include <BlynkSimpleEsp32.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
char ssid[] = PROJECT_WIFI_SSID;
char pass[] = PROJECT_WIFI_PASSWORD;
// -------------------------------------------------------
// Hardware Pins
// -------------------------------------------------------
const int sensorPin = 34;
const int motorIN1  = 18;
const int motorIN2  = 19;
const int buzzerPin = 5;

// -------------------------------------------------------
// Smoothing
// -------------------------------------------------------
const int SMOOTH_SAMPLES = 20;
int       sensorReadings[SMOOTH_SAMPLES];
int       readIndex     = 0;
long      runningTotal  = 0;
int       smoothedValue = 0;

// -------------------------------------------------------
// Thresholds change if needed based on your sensor's calibration and environment.
// -------------------------------------------------------
const int normalAirBase   = 2240;
const int dangerThreshold = 2330;

// -------------------------------------------------------
// State Variables (Edge-Triggered Architecture)
// -------------------------------------------------------
bool currentSmokeState  = false; 
bool previousSmokeState = false; // Transition detect karne ke liye
bool engineRunning      = true;  // Core engine hardware state
bool manualOverride     = false; 

// LCD tracking
bool previousEngineState = false;
bool lcdNeedsUpdate      = true; 

// -------------------------------------------------------
// Objects
// -------------------------------------------------------
LiquidCrystal_I2C lcd(0x27, 16, 2);
BlynkTimer timer;

// -------------------------------------------------------
// On connect, push initial engine state to Blynk server
// -------------------------------------------------------
BLYNK_CONNECTED() {
  Blynk.virtualWrite(V3, engineRunning ? 1 : 0);
  Serial.println(">>> Blynk Connected - UI Synced with Hardware");
}

// -------------------------------------------------------
// V3 - Manual Override from Blynk App
// -------------------------------------------------------
BLYNK_WRITE(V3) {
  bool newCommand = (param.asInt() == 1);
  if (newCommand != engineRunning) {
    engineRunning  = newCommand;
    manualOverride = true; // User ne manual command di
    lcdNeedsUpdate = true; 
    Serial.print(">>> EVENT: Manual App Override -> Engine ");
    Serial.println(engineRunning ? "ON" : "OFF");
  }
}

// -------------------------------------------------------
// LCD Update - 4 Quadrant Logic
// -------------------------------------------------------
void updateLCD(bool isRunning, bool isSmoke) {
  lcd.clear();
  if (isRunning && !isSmoke) {
    // Normal Safe
    lcd.setCursor(0, 0); lcd.print("Status: SAFE    ");
    lcd.setCursor(0, 1); lcd.print("Engine: RUNNING ");
  } 
  else if (!isRunning && isSmoke) {
    // Auto Halt on Danger
    lcd.setCursor(0, 0); lcd.print("SMOKE DETECTED! ");
    lcd.setCursor(0, 1); lcd.print("Engine: HALTED  ");
  } 
  else if (isRunning && isSmoke) {
    // Force Started during Danger
    lcd.setCursor(0, 0); lcd.print("DANGER: FORCE ON");
    lcd.setCursor(0, 1); lcd.print("Engine: RUNNING ");
  } 
  else if (!isRunning && !isSmoke) {
    // Manual Stop during Safe
    lcd.setCursor(0, 0); lcd.print("Manual: STOPPED ");
    lcd.setCursor(0, 1); lcd.print("Engine: OFF     ");
  }
}

// -------------------------------------------------------
// MAIN ROUTINE - runs every 500ms via BlynkTimer
// -------------------------------------------------------
void systemRoutine() {

  // STEP 1: READ + SMOOTH
  int rawValue = analogRead(sensorPin);
  runningTotal -= sensorReadings[readIndex];
  sensorReadings[readIndex] = rawValue;
  runningTotal += rawValue;
  readIndex     = (readIndex + 1) % SMOOTH_SAMPLES;
  smoothedValue = runningTotal / SMOOTH_SAMPLES;

  // STEP 2: PERCENTAGE CALCULATION
  int lockedValue     = constrain(smoothedValue, normalAirBase, dangerThreshold);
  int smokePercentage = map(lockedValue, normalAirBase, dangerThreshold, 0, 100);

  // STEP 3: EDGE-TRIGGERED LOGIC (Auto Auto-Stop & Auto-Restart)
  currentSmokeState = (smoothedValue >= dangerThreshold);

  if (currentSmokeState == true && previousSmokeState == false) {
    // EVENT: Environment just became Dangerous
    engineRunning = false;
    manualOverride = false;
    lcdNeedsUpdate = true;
    
    if (Blynk.connected()) {
      Blynk.virtualWrite(V3, 0); // V3 Button Sync to OFF
      Blynk.logEvent("smoke_alert", "Danger: Smoke Detected! Engine Halted.");
      Serial.println(">>> NOTIFICATION SENT: Smoke Alert <<<");
    }
  } 
  else if (currentSmokeState == false && previousSmokeState == true) {
    // EVENT: Environment just cleared and became Safe
    engineRunning = true;
    manualOverride = false;
    lcdNeedsUpdate = true;

    if (Blynk.connected()) {
      Blynk.virtualWrite(V3, 1); // V3 Button Auto Sync to ON
      Serial.println(">>> EVENT: Auto-Restart Triggered. V3 Synced. <<<");
    }
  }
  
  previousSmokeState = currentSmokeState;

  // STEP 4: SEND GAUGE TO BLYNK
  if (Blynk.connected()) {
    Blynk.virtualWrite(V0, smokePercentage);
  }

  // STEP 5: DEBUG SERIAL
  Serial.print("Raw: ");       Serial.print(rawValue);
  Serial.print(" | Smooth: "); Serial.print(smoothedValue);
  Serial.print(" | %: ");      Serial.print(smokePercentage);
  Serial.print(" | Env: ");    Serial.print(currentSmokeState ? "DANGER" : "SAFE");
  Serial.print(" | Engine: "); Serial.println(engineRunning ? "RUNNING" : "STOPPED");

  // STEP 6: HARDWARE OUTPUT + BLYNK LEDs
  if (engineRunning) {
    digitalWrite(motorIN1,  HIGH);
    digitalWrite(motorIN2,  LOW);
    digitalWrite(buzzerPin, LOW);   

    if (Blynk.connected()) {
      Blynk.virtualWrite(V1, 255); // Green LED ON
      Blynk.virtualWrite(V2, 0);   // Red LED OFF
    }
  } else {
    digitalWrite(motorIN1, LOW);
    digitalWrite(motorIN2, LOW);
    
    // Buzzer tab baje jab physically smoke ho (Bhalay manually band kiya ho)
    digitalWrite(buzzerPin, currentSmokeState ? HIGH : LOW); 

    if (Blynk.connected()) {
      Blynk.virtualWrite(V1, 0);   // Green LED OFF
      Blynk.virtualWrite(V2, 255); // Red LED ON
    }
  }

  // STEP 7: LCD UPDATE
  if (engineRunning != previousEngineState || lcdNeedsUpdate) {
    updateLCD(engineRunning, currentSmokeState);
    previousEngineState = engineRunning;
    lcdNeedsUpdate = false; 
  }
}

// -------------------------------------------------------
// SETUP
// -------------------------------------------------------
void setup() {
  Serial.begin(115200);

  pinMode(motorIN1,  OUTPUT);
  pinMode(motorIN2,  OUTPUT);
  pinMode(buzzerPin, OUTPUT);

  digitalWrite(motorIN1,  LOW);
  digitalWrite(motorIN2,  LOW);
  digitalWrite(buzzerPin, LOW);

  for (int i = 0; i < SMOOTH_SAMPLES; i++) {
    sensorReadings[i] = normalAirBase;
  }
  runningTotal  = (long)normalAirBase * SMOOTH_SAMPLES;
  smoothedValue = normalAirBase;

  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Booting System..");

  Serial.print("\nConnecting to: ");
  Serial.println(ssid);

  WiFi.begin(ssid, pass);
  Blynk.config(BLYNK_AUTH_TOKEN);

  int timeout = 0;
  while (WiFi.status() != WL_CONNECTED && timeout < 30) {
    delay(500);
    Serial.print(".");
    timeout++;
  }

  lcd.clear();
  lcd.setCursor(0, 0);
  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("\nWiFi Connected!");
    Serial.println(WiFi.localIP());
    lcd.print("WiFi Connected! ");
    Blynk.connect();
  } else {
    Serial.println("\nRunning Offline!");
    lcd.print("Running Offline!");
  }
  delay(1000);

  lcdNeedsUpdate = true;

  timer.setInterval(500L, systemRoutine);
  Serial.println("--- System Active ---");
}

// -------------------------------------------------------
// LOOP
// -------------------------------------------------------
void loop() {
  timer.run();
  if (WiFi.status() == WL_CONNECTED) {
    Blynk.run();
  }
}