// =====================================================
//          FIRE + SMOKE DETECTION SYSTEM
// =====================================================

// ---------------- PIN DEFINITIONS ----------------

// MQ-2 Smoke Sensor (analog)
#define SMOKE_PIN   A3

// Flame Sensor (digital)
#define FLAME_PIN   A4

// Buzzer
#define BUZZER_PIN  3


// ---------------- THRESHOLD ----------------
// Adjust after testing
int smokeThreshold = 300;


// =====================================================
//                      SETUP
// =====================================================
void setup() {

  // Flame sensor input
  pinMode(FLAME_PIN, INPUT);

  // Buzzer output
  pinMode(BUZZER_PIN, OUTPUT);

  Serial.begin(9600);

  Serial.println("FIRE + SMOKE SYSTEM STARTED");
}


// =====================================================
//                       LOOP
// =====================================================
void loop() {

  // Read smoke sensor (MQ-2)
  int smokeValue = analogRead(SMOKE_PIN);

  // Read flame sensor
  int flameDetected = digitalRead(FLAME_PIN);


  // =================================================
  // SERIAL MONITOR OUTPUT
  // =================================================
  Serial.print("Smoke: ");
  Serial.print(smokeValue);

  Serial.print(" | Flame: ");
  Serial.println(flameDetected);


  // =================================================
  // FIRE / SMOKE CONDITION
  // =================================================
  if (smokeValue > smokeThreshold || flameDetected == LOW) {

    // TURN ON BUZZER
    digitalWrite(BUZZER_PIN, HIGH);

    Serial.println("⚠ FIRE / SMOKE DETECTED");
  }
  else {

    // TURN OFF BUZZER
    digitalWrite(BUZZER_PIN, LOW);

    Serial.println("✅ SAFE");
  }


  delay(500);
}