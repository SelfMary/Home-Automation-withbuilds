//
// =====================================================
//          SMOKE + FLAME DETECTION SYSTEM
// =====================================================


// =====================================================
//                  PIN DEFINITIONS
// =====================================================

#define SMOKE_PIN   A3
#define FLAME_PIN   A4
#define BUZZER_PIN  3


// =====================================================
//                  THRESHOLDS
// =====================================================

int smokeThreshold = 300;
int flameThreshold = 300;


// =====================================================
//                      SETUP
// =====================================================

void setup() {

  Serial.begin(9600);

  pinMode(BUZZER_PIN, OUTPUT);

  digitalWrite(BUZZER_PIN, LOW);

  Serial.println("=================================");
  Serial.println(" SMOKE + FLAME SYSTEM STARTED ");
  Serial.println("=================================");
}


// =====================================================
//                       LOOP
// =====================================================

void loop() {

  // =================================================
  // READ SENSOR VALUES
  // =================================================

  int smokeValue = analogRead(SMOKE_PIN);

  int flameValue = analogRead(FLAME_PIN);


  // =================================================
  // DETECTION LOGIC
  // =================================================

  bool smokeDetected = smokeValue > smokeThreshold;

  bool flameDetected = flameValue < flameThreshold;


  // =================================================
  // SERIAL MONITOR OUTPUT
  // =================================================

  Serial.println("\n========== SENSOR VALUES ==========");

  Serial.print("Smoke Value : ");
  Serial.println(smokeValue);

  Serial.print("Flame Value : ");
  Serial.println(flameValue);

  Serial.println("===================================");


  // =================================================
  // ALERT CONDITIONS
  // =================================================

  if (smokeDetected) {

    Serial.println("⚠ SMOKE DETECTED!");
  }

  if (flameDetected) {

    Serial.println("🔥 FLAME DETECTED!");
  }


  // =================================================
  // BUZZER CONTROL
  // =================================================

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
}