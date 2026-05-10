#include <Servo.h>

// =====================================================
//            SMART CURTAIN + WINDOW SYSTEM
// =====================================================


// =====================================================
//                  PIN DEFINITIONS
// =====================================================

// ---------- LDR ----------
const int ldrPin = A1;

// ---------- RAIN SENSOR ----------
const int rainPin = A2;

// ---------- CURTAIN RELAY ----------
const int curtainRelay = 8;   // IN4

// ---------- WINDOW SERVO ----------
const int servoPin = 9;


// =====================================================
//                  SERVO OBJECT
// =====================================================

Servo windowServo;


// =====================================================
//                  SETTINGS
// =====================================================

// ---------- WINDOW ----------
const int WINDOW_OPEN  = 0;
const int WINDOW_CLOSE = 90;

const int rainThreshold = 500;


// ---------- CURTAIN ----------
const int lightThreshold = 500;
const int hysteresis     = 50;

// Motor ON time
const int curtainRunTime = 3000;


// =====================================================
//                  STATES
// =====================================================

bool windowClosed   = false;
bool curtainsClosed = false;


// =====================================================
//                  SETUP
// =====================================================

void setup() {

  Serial.begin(9600);

  // =================================================
  // CURTAIN RELAY SETUP
  // =================================================

  pinMode(curtainRelay, OUTPUT);

  // Relay OFF
  // ACTIVE LOW relay assumed
  digitalWrite(curtainRelay, HIGH);


  // =================================================
  // WINDOW SERVO SETUP
  // =================================================

  windowServo.attach(servoPin);

  // Start with window open
  windowServo.write(WINDOW_OPEN);


  // =================================================
  // SERIAL START MESSAGE
  // =================================================

  Serial.println("====================================");
  Serial.println(" SMART CURTAIN + WINDOW SYSTEM ");
  Serial.println("====================================");
}


// =====================================================
//                    MAIN LOOP
// =====================================================

void loop() {

  // =================================================
  // READ SENSOR VALUES
  // =================================================

  int ldrValue  = analogRead(ldrPin);
  int rainValue = analogRead(rainPin);


  // =================================================
  // SERIAL MONITOR OUTPUT
  // =================================================

  Serial.println("\n========== SENSOR VALUES ==========");

  Serial.print("LDR Value   : ");
  Serial.println(ldrValue);

  Serial.print("Rain Value  : ");
  Serial.println(rainValue);

  Serial.println("===================================");


  // =================================================
  // WINDOW SYSTEM
  // Rain detected → Close window
  // No rain       → Open window
  // =================================================

  if (!windowClosed && rainValue < rainThreshold) {

    closeWindow();
  }

  else if (windowClosed &&
           rainValue > rainThreshold + 50) {

    openWindow();
  }


  // =================================================
  // CURTAIN SYSTEM
  // DARK → Close curtains
  // LIGHT → Reset state only
  // =================================================

  if (!curtainsClosed &&
      ldrValue < lightThreshold - hysteresis) {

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


// =====================================================
//                WINDOW FUNCTIONS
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
//               CURTAIN FUNCTIONS
// =====================================================

void closeCurtains() {

  Serial.println("🌙 Dark detected");
  Serial.println("⬇ Closing curtains");

  // Relay ON
  // ACTIVE LOW relay
  digitalWrite(curtainRelay, LOW);

  // Run motor
  delay(curtainRunTime);

  // Relay OFF
  digitalWrite(curtainRelay, HIGH);

  curtainsClosed = true;

  Serial.println("🛑 Curtain motor stopped");
}