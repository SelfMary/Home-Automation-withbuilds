#include <Arduino.h>
#include <Servo.h>

// =====================================================
//                SHARED GLOBAL OBJECTS
// =====================================================

Servo windowServo;


// =====================================================
//          SMOKE + FLAME DETECTION SYSTEM
// =====================================================

// Pins
#define SMOKE_PIN   A3
#define FLAME_PIN   A4
#define BUZZER_PIN  3

int smokeThreshold = 300;
int flameThreshold = 300;


// =====================================================
//          TEMPERATURE CONTROL SYSTEM
// =====================================================

// Sensor
const int lm35Pin = A5;

// LEDs
const int redPin    = 22;
const int yellowPin = 24;
const int greenPin  = 26;
const int whitePin  = 28;

// Relays
const int bulbRelay = 30;
const int fanRelay  = 32;


// =====================================================
//          WATER LEVEL SYSTEM
// =====================================================

const int waterSensorPin = A0;
const int waterRedLED    = 4;
const int relayPin       = 5;
const int waterGreenLED  = 6;

const int thresholdValue = 300;


// =====================================================
//      SMART CURTAIN + WINDOW SYSTEM
// =====================================================

// Sensors
const int ldrPin  = A1;
const int rainPin = A2;

// Curtain relay + servo
const int curtainRelay = 8;
const int servoPin     = 9;

// Settings
const int WINDOW_OPEN  = 0;
const int WINDOW_CLOSE = 90;

const int rainThreshold = 500;
const int lightThreshold = 500;
const int hysteresis     = 50;
const int curtainRunTime = 3000;

// States
bool windowClosed   = false;
bool curtainsClosed = false;


// =====================================================
//                      SETUP
// =====================================================

void setup() {

  Serial.begin(9600);

  // ---------------- SMOKE ----------------
  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);

  // ---------------- TEMP ----------------
  pinMode(redPin, OUTPUT);
  pinMode(yellowPin, OUTPUT);
  pinMode(greenPin, OUTPUT);
  pinMode(whitePin, OUTPUT);
  pinMode(bulbRelay, OUTPUT);
  pinMode(fanRelay, OUTPUT);

  digitalWrite(bulbRelay, HIGH);
  digitalWrite(fanRelay, HIGH);

  // ---------------- WATER ----------------
  pinMode(relayPin, OUTPUT);
  pinMode(waterRedLED, OUTPUT);
  pinMode(waterGreenLED, OUTPUT);

  digitalWrite(relayPin, HIGH);

  // ---------------- CURTAIN ----------------
  pinMode(curtainRelay, OUTPUT);
  digitalWrite(curtainRelay, HIGH);

  windowServo.attach(servoPin);
  windowServo.write(WINDOW_OPEN);

  // ---------------- STARTUP MESSAGES ----------------
  Serial.println("=================================");
  Serial.println(" SMOKE + FLAME SYSTEM STARTED ");
  Serial.println("=================================");

  Serial.println("\n==============================");
  Serial.println(" THERMOSTAT SYSTEM STARTED ");
  Serial.println("==============================\n");

  Serial.println("=================================");
  Serial.println(" WATER LEVEL SYSTEM STARTED ");
  Serial.println("=================================");

  Serial.println("====================================");
  Serial.println(" SMART CURTAIN + WINDOW SYSTEM ");
  Serial.println("====================================");
}


// =====================================================
//                  TEMPERATURE FUNCTION
// =====================================================

float readTemp() {

  int sum = 0;

  for (int i = 0; i < 10; i++) {
    sum += analogRead(lm35Pin);
    delay(5);
  }

  float raw = sum / 10.0;
  float voltage = raw * (5.0 / 1023.0);

  return voltage * 100.0;
}


// =====================================================
//               WINDOW FUNCTIONS
// =====================================================

void closeWindow() {

  Serial.println("🌧 Rain detected");
  Serial.println("🪟 Closing window");

  windowServo.write(WINDOW_CLOSE);
  windowClosed = true;

  delay(1000);
}

void openWindow() {

  Serial.println("☀ No rain detected");
  Serial.println("🪟 Opening window");

  windowServo.write(WINDOW_OPEN);
  windowClosed = false;

  delay(1000);
}


// =====================================================
//               CURTAIN FUNCTION
// =====================================================

void closeCurtains() {

  Serial.println("🌙 Dark detected");
  Serial.println("⬇ Closing curtains");

  digitalWrite(curtainRelay, LOW);
  delay(curtainRunTime);
  digitalWrite(curtainRelay, HIGH);

  curtainsClosed = true;

  Serial.println("🛑 Curtain motor stopped");
}


// =====================================================
//                       LOOP
// =====================================================

void loop() {

  // =================================================
  // SMOKE + FLAME
  // =================================================

  int smokeValue = analogRead(SMOKE_PIN);
  int flameValue = analogRead(FLAME_PIN);

  bool smokeDetected = smokeValue > smokeThreshold;
  bool flameDetected = flameValue < flameThreshold;

  Serial.println("\n========== SENSOR VALUES ==========");
  Serial.print("Smoke Value : "); Serial.println(smokeValue);
  Serial.print("Flame Value : "); Serial.println(flameValue);
  Serial.println("===================================");

  if (smokeDetected) Serial.println("⚠ SMOKE DETECTED!");
  if (flameDetected) Serial.println("🔥 FLAME DETECTED!");

  if (smokeDetected || flameDetected) {
    digitalWrite(BUZZER_PIN, HIGH);
    Serial.println("🚨 BUZZER ON");
  } else {
    digitalWrite(BUZZER_PIN, LOW);
    Serial.println("✅ SYSTEM NORMAL");
    Serial.println("🔕 BUZZER OFF");
  }

  Serial.println("---------------------------------");

  delay(500);


  // =================================================
  // TEMPERATURE SYSTEM
  // =================================================

  float tempC = readTemp();

  digitalWrite(redPin, LOW);
  digitalWrite(yellowPin, LOW);
  digitalWrite(greenPin, LOW);
  digitalWrite(whitePin, LOW);

  digitalWrite(bulbRelay, HIGH);
  digitalWrite(fanRelay, HIGH);

  if (tempC > 30.0) {

    digitalWrite(redPin, HIGH);
    digitalWrite(fanRelay, LOW);

    Serial.println("🔴 HOT → FAN ON");
  }

  else if (tempC < 10.0) {

    digitalWrite(greenPin, HIGH);
    digitalWrite(whitePin, HIGH);
    digitalWrite(bulbRelay, LOW);

    Serial.println("❄️ COLD → BULB ON");
  }

  else {
    digitalWrite(yellowPin, HIGH);
    Serial.println("🟡 NORMAL → ALL OFF");
  }

  Serial.print("Temperature: ");
  Serial.print(tempC);
  Serial.println(" °C");

  Serial.println("--------------------------------\n");

  delay(1000);


  // =================================================
  // WATER LEVEL SYSTEM
  // =================================================

  int waterLevel = analogRead(waterSensorPin);

  Serial.println("\n========== WATER STATUS ==========");
  Serial.print("Water Level : ");
  Serial.println(waterLevel);
  Serial.println("==================================");

  if (waterLevel < thresholdValue) {

    Serial.println("🔴 LOW WATER DETECTED");

    digitalWrite(waterRedLED, HIGH);
    digitalWrite(waterGreenLED, LOW);
    digitalWrite(relayPin, LOW);

    Serial.println("🚰 PUMP ON");
  }

  else {

    Serial.println("🟢 WATER LEVEL OK");

    digitalWrite(waterRedLED, LOW);
    digitalWrite(waterGreenLED, HIGH);
    digitalWrite(relayPin, HIGH);

    Serial.println("🚰 PUMP OFF");
  }

  Serial.println("---------------------------------");

  delay(500);


  // =================================================
  // CURTAIN + WINDOW SYSTEM
  // =================================================

  int ldrValue  = analogRead(ldrPin);
  int rainValue = analogRead(rainPin);

  Serial.println("\n========== SENSOR VALUES ==========");
  Serial.print("LDR Value   : "); Serial.println(ldrValue);
  Serial.print("Rain Value  : "); Serial.println(rainValue);
  Serial.println("===================================");

  if (!windowClosed && rainValue < rainThreshold) {
    closeWindow();
  }
  else if (windowClosed && rainValue > rainThreshold + 50) {
    openWindow();
  }

  if (!curtainsClosed && ldrValue < lightThreshold - hysteresis) {
    closeCurtains();
  }
  else if (ldrValue > lightThreshold + hysteresis) {
    curtainsClosed = false;
    Serial.println("☀ Bright light detected");
    Serial.println("Curtains ready for next trigger");
  }

  Serial.println("===================================\n");

  delay(1000);
}