#include <Arduino.h>

// =====================================================
//          TEMPERATURE CONTROL SYSTEM
// =====================================================

// ---------------- SENSOR ----------------
const int lm35Pin = A5;

// ---------------- LEDS ----------------
const int redPin    = 22;
const int yellowPin = 24;
const int greenPin  = 26;
const int whitePin  = 28;

// ---------------- RELAYS (SWAPPED) ----------------
// IN3 → BULB (heater)
const int bulbRelay = 30;

// IN2 → FAN (cooling)
const int fanRelay = 32;


// =====================================================
//                  SETUP
// =====================================================
void setup() {

  Serial.begin(9600);

  pinMode(redPin, OUTPUT);
  pinMode(yellowPin, OUTPUT);
  pinMode(greenPin, OUTPUT);
  pinMode(whitePin, OUTPUT);

  pinMode(bulbRelay, OUTPUT);
  pinMode(fanRelay, OUTPUT);

  // RELAYS OFF (ACTIVE LOW)
  digitalWrite(bulbRelay, HIGH);
  digitalWrite(fanRelay, HIGH);

  Serial.println("\n==============================");
  Serial.println(" THERMOSTAT SYSTEM STARTED ");
  Serial.println("==============================\n");
}


// =====================================================
//             STABLE TEMPERATURE READ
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
//                       LOOP
// =====================================================
void loop() {

  float tempC = readTemp();


  // =================================================
  // RESET ALL OUTPUTS
  // =================================================
  digitalWrite(redPin, LOW);
  digitalWrite(yellowPin, LOW);
  digitalWrite(greenPin, LOW);
  digitalWrite(whitePin, LOW);

  digitalWrite(bulbRelay, HIGH); // OFF
  digitalWrite(fanRelay, HIGH);  // OFF


  // =================================================
  // 🔴 HOT → FAN ON
  // =================================================
  if (tempC > 30.0) {

    digitalWrite(redPin, HIGH);

    digitalWrite(fanRelay, LOW);   // IN2 FAN ON

    Serial.println("🔴 HOT → FAN ON");
  }


  // =================================================
  // ❄️ COLD → BULB ON
  // =================================================
  else if (tempC < 10.0) {

    digitalWrite(greenPin, HIGH);
    digitalWrite(whitePin, HIGH);

    digitalWrite(bulbRelay, LOW);  // IN3 BULB ON

    Serial.println("❄️ COLD → BULB ON");
  }


  // =================================================
  // 🟡 NORMAL
  // =================================================
  else {

    digitalWrite(yellowPin, HIGH);

    Serial.println("🟡 NORMAL → ALL OFF");
  }


  // =================================================
  // SERIAL OUTPUT
  // =================================================
  Serial.print("Temperature: ");
  Serial.print(tempC);
  Serial.println(" °C");

  Serial.println("--------------------------------\n");

  delay(1000);
}