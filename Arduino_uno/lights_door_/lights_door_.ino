#include <Servo.h>

// =====================================================
//                SMART HOME AUTOMATION
// =====================================================
// Features:
// 1. PIR1 -> Instant indoor light
// 2. PIR2 -> Timed indoor light
// 3. LDR  -> Outdoor automatic light
// 4. IR Sensors -> Automatic servo door
// =====================================================


// =====================================================
//                    SERVO OBJECT
// =====================================================
Servo door;


// =====================================================
//                    PIN DEFINITIONS
// =====================================================

// ---------------- PIR SENSORS ----------------
// PIR1 -> instant ON/OFF light
const int pirInstant = 4;

// PIR2 -> timed light
const int pirTimer = 5;


// ---------------- RELAYS ----------------
// Relay 1 -> Indoor instant light
const int relay1 = 6;

// Relay 2 -> Indoor timed light
const int relay2 = 7;

// Relay 3 -> Outdoor light using LDR
const int relay3 = 8;


// ---------------- IR SENSORS ----------------
// Outside IR sensor
const int irOutside = 2;

// Inside IR sensor
const int irInside = 3;


// ---------------- LDR ----------------
const int ldrPin = A0;


// ---------------- SERVO ----------------
const int servoPin = 9;


// =====================================================
//                    SETTINGS
// =====================================================

// LDR threshold
// Lower value = darker environment
const int ldrThreshold = 500;


// Door remains open for this time
const unsigned long doorHoldTime = 3000; // 3 sec


// Timed relay ON duration after motion stops
const unsigned long relay2Delay = 8000; // 8 sec


// =====================================================
//                    VARIABLES
// =====================================================

// ---------- Relay 2 Timer ----------
unsigned long pir2LastMotion = 0;

// Stores ON/OFF state of relay2
bool pir2State = false;


// ---------- Door Timer ----------
unsigned long doorLastTrigger = 0;

// Stores current door state
bool doorState = false;


// =====================================================
//                        SETUP
// =====================================================
void setup() {

  // Start serial monitor
  Serial.begin(9600);


  // =================================================
  // INPUT PINS
  // =================================================
  pinMode(pirInstant, INPUT);
  pinMode(pirTimer, INPUT);

  pinMode(irOutside, INPUT);
  pinMode(irInside, INPUT);


  // =================================================
  // OUTPUT PINS
  // =================================================
  pinMode(relay1, OUTPUT);
  pinMode(relay2, OUTPUT);
  pinMode(relay3, OUTPUT);


  // =================================================
  // RELAYS OFF (ACTIVE LOW MODULE)
  // HIGH = OFF
  // LOW  = ON
  // =================================================
  digitalWrite(relay1, HIGH);
  digitalWrite(relay2, HIGH);
  digitalWrite(relay3, HIGH);


  // =================================================
  // SERVO SETUP
  // =================================================
  door.attach(servoPin);

  // Door initially closed
  door.write(0);


  // =================================================
  // START MESSAGE
  // =================================================
  Serial.println("\n==================================");
  Serial.println(" SMART HOME SYSTEM STARTED ");
  Serial.println("==================================\n");
}



// =====================================================
//                        LOOP
// =====================================================
void loop() {

  // =================================================
  // READ SENSOR VALUES
  // =================================================

  int pir1 = digitalRead(pirInstant);

  int pir2 = digitalRead(pirTimer);

  int irOut = digitalRead(irOutside);

  int irIn = digitalRead(irInside);

  int ldr = analogRead(ldrPin);



  // =================================================
  // RELAY 1 -> INSTANT INDOOR LIGHT
  // =================================================
  // Motion detected -> ON
  // No motion -> OFF immediately
  // =================================================

  if (pir1 == HIGH) {

    digitalWrite(relay1, LOW);

  } else {

    digitalWrite(relay1, HIGH);
  }



  // =================================================
  // RELAY 2 -> TIMED INDOOR LIGHT
  // =================================================
  // Motion -> ON immediately
  // No motion -> stay ON for some time
  // =================================================

  if (pir2 == HIGH) {

    // Store latest motion time
    pir2LastMotion = millis();

    // Turn ON only once
    if (!pir2State) {

      digitalWrite(relay2, LOW);

      pir2State = true;
    }
  }


  // Turn OFF after timer expires
  if (pir2State &&
      (millis() - pir2LastMotion > relay2Delay)) {

    digitalWrite(relay2, HIGH);

    pir2State = false;
  }



  // =================================================
  // RELAY 3 -> OUTDOOR LIGHT USING LDR
  // =================================================
  // Dark  -> Light ON
  // Bright -> Light OFF
  // =================================================

  if (ldr < ldrThreshold) {

    digitalWrite(relay3, LOW);

  } else {

    digitalWrite(relay3, HIGH);
  }



  // =================================================
  // AUTOMATIC DOOR SYSTEM
  // =================================================
  // If any IR sensor detects object:
  // -> Open door
  //
  // Door stays open for a few seconds
  // after object disappears
  // =================================================

  bool objectDetected =
      (irOut == LOW || irIn == LOW);


  // Object detected
  if (objectDetected) {

    // Reset door timer
    doorLastTrigger = millis();

    // Open door only once
    if (!doorState) {

      door.write(90);

      doorState = true;
    }
  }


  // Close door after hold time
  if (doorState &&
      (millis() - doorLastTrigger > doorHoldTime)) {

    door.write(0);

    doorState = false;
  }



  // =================================================
  // SERIAL MONITOR DISPLAY
  // =================================================

  Serial.println("\n================================");

  // ---------- SENSOR STATES ----------
  Serial.print("PIR1 Instant Motion : ");
  Serial.println(pir1);

  Serial.print("PIR2 Timed Motion   : ");
  Serial.println(pir2);

  Serial.print("IR Outside          : ");
  Serial.println(irOut);

  Serial.print("IR Inside           : ");
  Serial.println(irIn);

  Serial.print("LDR Value           : ");
  Serial.println(ldr);

  Serial.println("--------------------------------");


  // ---------- RELAY STATES ----------
  Serial.print("Relay1 Instant Light : ");
  Serial.println(
    digitalRead(relay1) == LOW ? "ON" : "OFF"
  );

  Serial.print("Relay2 Timed Light   : ");
  Serial.println(
    pir2State ? "ON" : "OFF"
  );

  Serial.print("Relay3 Outdoor Light : ");
  Serial.println(
    ldr < ldrThreshold ? "ON" : "OFF"
  );

  Serial.println("--------------------------------");


  // ---------- DOOR STATE ----------
  Serial.print("Door State : ");
  Serial.println(
    doorState ? "OPEN" : "CLOSED"
  );

  Serial.print("Door Timer : ");
  Serial.print(millis() - doorLastTrigger);
  Serial.println(" ms");

  Serial.println("================================");


  // Small delay for stable serial output
  delay(300);
}