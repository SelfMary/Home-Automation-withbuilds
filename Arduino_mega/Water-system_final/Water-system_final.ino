//
// =====================================================
//             WATER LEVEL CONTROL SYSTEM
// =====================================================


// =====================================================
//                  PIN DEFINITIONS
// =====================================================

const int waterSensorPin = A0;

const int redLED   = 4;

const int relayPin = 5;

const int greenLED = 6;


// =====================================================
//                  SETTINGS
// =====================================================

const int thresholdValue = 300;


// =====================================================
//                      SETUP
// =====================================================

void setup() {

  Serial.begin(9600);

  pinMode(relayPin, OUTPUT);

  pinMode(redLED, OUTPUT);

  pinMode(greenLED, OUTPUT);


  // =================================================
  // INITIAL STATES
  // =================================================

  // ACTIVE LOW relay OFF
  digitalWrite(relayPin, HIGH);

  digitalWrite(redLED, LOW);

  digitalWrite(greenLED, LOW);


  Serial.println("=================================");
  Serial.println(" WATER LEVEL SYSTEM STARTED ");
  Serial.println("=================================");
}


// =====================================================
//                       LOOP
// =====================================================

void loop() {

  // =================================================
  // READ WATER SENSOR
  // =================================================

  int waterLevel = analogRead(waterSensorPin);


  // =================================================
  // SERIAL MONITOR
  // =================================================

  Serial.println("\n========== WATER STATUS ==========");

  Serial.print("Water Level : ");

  Serial.println(waterLevel);

  Serial.println("==================================");


  // =================================================
  // LOW WATER CONDITION
  // =================================================

  if (waterLevel < thresholdValue) {

    Serial.println("🔴 LOW WATER DETECTED");

    // LEDs
    digitalWrite(redLED, HIGH);

    digitalWrite(greenLED, LOW);

    // ACTIVE LOW relay ON
    digitalWrite(relayPin, LOW);

    Serial.println("🚰 PUMP ON");
  }


  // =================================================
  // NORMAL WATER LEVEL
  // =================================================

  else {

    Serial.println("🟢 WATER LEVEL OK");

    // LEDs
    digitalWrite(redLED, LOW);

    digitalWrite(greenLED, HIGH);

    // Relay OFF
    digitalWrite(relayPin, HIGH);

    Serial.println("🚰 PUMP OFF");
  }

  Serial.println("---------------------------------");

  delay(500);
}