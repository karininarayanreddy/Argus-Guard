
#include "secrets.h"

#include <WiFiS3.h>
#include <BlynkSimpleWifi.h>
#include <SPI.h>
#include <MFRC522.h>
#include <Wire.h>
#include <MPU6050.h>
#include <DHT.h>

// --------------------------------------------------
// PIN DEFINITIONS
// --------------------------------------------------

#define DHTPIN          7
#define DHTTYPE         DHT11
#define GAS_PIN         A0
#define PIR_PIN         8
#define BUZZER_PIN      3
#define LED_PIN         4
#define BUTTON_PIN      6
#define RST_PIN         9
#define SS_PIN          10

// --------------------------------------------------
// CONFIGURED THRESHOLDS
// --------------------------------------------------

#define TEMP_THRESHOLD       35.0
#define GAS_THRESHOLD        350
#define WARNING_COUNTDOWN    10

#define IMPACT_THRESHOLD     40000
#define FALL_COOLDOWN        3000UL

// --------------------------------------------------
// NETWORK CONFIGURATION
// Credentials are stored in the private secrets.h
// file and must not be committed to GitHub.
// --------------------------------------------------

char ssid[] = WIFI_SSID;
char pass[] = WIFI_PASSWORD;

// --------------------------------------------------
// HARDWARE OBJECTS
// --------------------------------------------------

DHT dht(DHTPIN, DHTTYPE);
MPU6050 mpu;
MFRC522 rfid(SS_PIN, RST_PIN);

BlynkTimer timer;

// --------------------------------------------------
// WORKER CONFIGURATION
// --------------------------------------------------

String authorizedCard = "E7 B7 D5 06";
String workerID = "W-014";

bool workerIdentified = false;

// --------------------------------------------------
// SYSTEM STATE
// 0 = Standby
// 1 = Active Monitoring
// 2 = Warning Countdown
// 3 = Emergency
// --------------------------------------------------

int systemState = 0;

// --------------------------------------------------
// COUNTDOWN VARIABLES
// --------------------------------------------------

int countdownSeconds = WARNING_COUNTDOWN;

unsigned long lastTickTime = 0;

String hazardType = "";

// --------------------------------------------------
// WARNING INDICATOR VARIABLES
// --------------------------------------------------

unsigned long lastBlinkTime = 0;

bool ledState = false;

// --------------------------------------------------
// SENSOR TIMERS
// --------------------------------------------------

unsigned long lastSensorRead = 0;
unsigned long lastFallCheck = 0;

// --------------------------------------------------
// EVENT FLAGS
// --------------------------------------------------

bool emergencySent = false;

// --------------------------------------------------
// BLYNK TELEMETRY
// Sends sensor readings and system state.
// --------------------------------------------------

void sendToBlynk() {

  if (!workerIdentified) {
    return;
  }

  float temperature = dht.readTemperature();
  float humidity = dht.readHumidity();

  int gasValue = analogRead(GAS_PIN);
  int pirState = digitalRead(PIR_PIN);

  int16_t ax, ay, az, gx, gy, gz;

  mpu.getMotion6(&ax, &ay, &az, &gx, &gy, &gz);

  long totalAccel =
      abs(ax) + abs(ay) + abs(az);

  if (!isnan(temperature)) {
    Blynk.virtualWrite(V0, temperature);
    Blynk.virtualWrite(V1, humidity);
  }

  Blynk.virtualWrite(V2, gasValue);
  Blynk.virtualWrite(V3, pirState);
  Blynk.virtualWrite(V4, totalAccel);
  Blynk.virtualWrite(V6, workerID);

  if (systemState == 1) {

    Blynk.virtualWrite(V5, "SAFE");
    Blynk.virtualWrite(V7, "None");

  } else if (systemState == 2) {

    Blynk.virtualWrite(V5, "WARNING");
    Blynk.virtualWrite(V7, hazardType);

  } else if (systemState == 3) {

    Blynk.virtualWrite(V5, "EMERGENCY");
    Blynk.virtualWrite(V7, hazardType);
  }
}

// --------------------------------------------------
// RFID CARD READING
// --------------------------------------------------

String readRFID() {

  if (!rfid.PICC_IsNewCardPresent()) {
    return "";
  }

  if (!rfid.PICC_ReadCardSerial()) {
    return "";
  }

  String cardID = "";

  for (byte i = 0; i < rfid.uid.size; i++) {

    cardID += (
      rfid.uid.uidByte[i] < 0x10 ? " 0" : " "
    );

    cardID += String(rfid.uid.uidByte[i], HEX);
  }

  cardID.trim();
  cardID.toUpperCase();

  rfid.PICC_HaltA();

  return cardID;
}

// --------------------------------------------------
// LOCAL WARNING INDICATORS
// --------------------------------------------------

void blinkWarning(int interval) {

  unsigned long now = millis();

  if (now - lastBlinkTime >= (unsigned long)interval) {

    ledState = !ledState;

    digitalWrite(LED_PIN, ledState);
    digitalWrite(BUZZER_PIN, ledState);

    lastBlinkTime = now;
  }
}

void stopWarning() {

  digitalWrite(LED_PIN, LOW);
  digitalWrite(BUZZER_PIN, LOW);

  ledState = false;
}

// --------------------------------------------------
// START WARNING COUNTDOWN
// --------------------------------------------------

void startWarningCountdown(String hazard) {

  systemState = 2;
  hazardType = hazard;

  lastTickTime = millis();

  countdownSeconds = WARNING_COUNTDOWN;
  emergencySent = false;

  Serial.println("=========================");
  Serial.print("WARNING: ");
  Serial.println(hazardType);
  Serial.println("Press button within 10 seconds!");
  Serial.println("=========================");

  Blynk.virtualWrite(V5, "WARNING");
  Blynk.virtualWrite(V7, hazardType);
}

// --------------------------------------------------
// RETURN TO ACTIVE MONITORING
// --------------------------------------------------

void workerSafe() {

  systemState = 1;

  stopWarning();

  countdownSeconds = WARNING_COUNTDOWN;

  hazardType = "";

  emergencySent = false;

  lastFallCheck = millis();

  Serial.println("=========================");
  Serial.println("WARNING ACKNOWLEDGED");
  Serial.println("Returning to monitoring...");
  Serial.println("=========================");

  Blynk.virtualWrite(V5, "SAFE");
  Blynk.virtualWrite(V7, "None");
}

// --------------------------------------------------
// EMERGENCY ESCALATION
// --------------------------------------------------

void triggerEmergency() {

  systemState = 3;

  Serial.println("=========================");
  Serial.println("EMERGENCY!");
  Serial.print("Worker: ");
  Serial.println(workerID);
  Serial.print("Hazard: ");
  Serial.println(hazardType);
  Serial.println("NO RESPONSE!");
  Serial.println("=========================");

  Blynk.virtualWrite(V5, "EMERGENCY");
  Blynk.virtualWrite(V7, hazardType);

  if (!emergencySent) {

    emergencySent = true;

    Blynk.logEvent(
      "emergency_alert",
      String("EMERGENCY! Worker: ") +
      workerID +
      " | Hazard: " +
      hazardType +
      " | Location: [CONFIGURE SITE LOCATION]" +
      " | NO RESPONSE!"
    );

    Serial.println("Emergency event submitted to Blynk.");
  }
}

// --------------------------------------------------
// MPU6050 IMPACT DETECTION
// --------------------------------------------------

bool detectFall() {

  if (millis() - lastFallCheck < FALL_COOLDOWN) {
    return false;
  }

  int16_t ax, ay, az, gx, gy, gz;

  mpu.getMotion6(&ax, &ay, &az, &gx, &gy, &gz);

  long totalAccel =
      abs(ax) + abs(ay) + abs(az);

  if (totalAccel > IMPACT_THRESHOLD) {

    lastFallCheck = millis();

    Serial.print(">>> HARD IMPACT DETECTED! Force: ");
    Serial.println(totalAccel);

    return true;
  }

  return false;
}

// --------------------------------------------------
// BLYNK CONNECTION CALLBACK
// --------------------------------------------------

BLYNK_CONNECTED() {

  Serial.println("Blynk connected!");

  Blynk.virtualWrite(V5, "WAITING FOR RFID");
  Blynk.virtualWrite(V6, "None");
  Blynk.virtualWrite(V7, "None");
}

// --------------------------------------------------
// SETUP
// --------------------------------------------------

void setup() {

  Serial.begin(9600);

  Wire.begin();
  SPI.begin();

  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(LED_PIN, OUTPUT);
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  pinMode(PIR_PIN, INPUT);

  dht.begin();

  mpu.initialize();

  rfid.PCD_Init();

  digitalWrite(BUZZER_PIN, LOW);
  digitalWrite(LED_PIN, LOW);

  Serial.println("=========================");
  Serial.println("ARGUS GUARD STARTING...");
  Serial.println("=========================");
  Serial.println("Connecting to WiFi...");

  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);

  Serial.println("Connected to Blynk!");

  timer.setInterval(2000L, sendToBlynk);

  Serial.println("Scan RFID card to begin.");
}

// --------------------------------------------------
// MAIN LOOP
// --------------------------------------------------

void loop() {

  Blynk.run();
  timer.run();

  // STATE 0: WAITING FOR RFID

  if (systemState == 0) {

    String card = readRFID();

    if (card != "") {

      card.toUpperCase();
      authorizedCard.toUpperCase();

      if (card == authorizedCard) {

        workerIdentified = true;
        systemState = 1;

        Serial.println("=========================");
        Serial.print("Worker Identified: ");
        Serial.println(workerID);
        Serial.println("Monitoring started.");
        Serial.println("=========================");

        Blynk.virtualWrite(V6, workerID);
        Blynk.virtualWrite(V5, "SAFE");

      } else {

        Serial.println("Unknown card. Access denied.");
      }
    }

    return;
  }

  // STATE 3: EMERGENCY

  if (systemState == 3) {

    blinkWarning(150);

    if (digitalRead(BUTTON_PIN) == LOW) {

      delay(50);

      if (digitalRead(BUTTON_PIN) == LOW) {

        Serial.println("Emergency acknowledged by button.");

        workerSafe();
      }
    }

    return;
  }

  // STATE 2: WARNING COUNTDOWN

  if (systemState == 2) {

    blinkWarning(300);

    if (digitalRead(BUTTON_PIN) == LOW) {

      delay(50);

      if (digitalRead(BUTTON_PIN) == LOW) {

        workerSafe();

        return;
      }
    }

    unsigned long now = millis();

    if (now - lastTickTime >= 1000UL) {

      lastTickTime = now;

      countdownSeconds--;

      Serial.print("Time remaining: ");
      Serial.print(countdownSeconds);
      Serial.print("s | ");
      Serial.println(hazardType);

      Blynk.virtualWrite(
        V5,
        String("WARNING ") + countdownSeconds + "s"
      );

      if (countdownSeconds <= 0) {
        triggerEmergency();
      }
    }

    return;
  }

  // STATE 1: ACTIVE MONITORING

  // Priority 1: Impact detection

  if (detectFall()) {

    startWarningCountdown("POSSIBLE FALL / IMPACT");

    return;
  }

  // Environmental sensors are checked every 2 seconds.

  unsigned long now = millis();

  if (now - lastSensorRead >= 2000UL) {

    lastSensorRead = now;

    float temperature = dht.readTemperature();
    float humidity = dht.readHumidity();

    int gasValue = analogRead(GAS_PIN);
    int pirState = digitalRead(PIR_PIN);

    Serial.println("-------------------------");

    Serial.print("Worker    : ");
    Serial.println(workerID);

    if (!isnan(temperature)) {

      Serial.print("Temp       : ");
      Serial.print(temperature);
      Serial.println(" C");

      Serial.print("Humidity   : ");
      Serial.print(humidity);
      Serial.println("%");

    } else {

      Serial.println("Temp      : Reading...");
    }

    Serial.print("Gas       : ");
    Serial.println(gasValue);

    Serial.print("PIR       : ");
    Serial.println(pirState ? "Motion" : "No motion");

    // Priority 2: Gas detection

    if (gasValue > GAS_THRESHOLD) {

      startWarningCountdown("HIGH GAS LEVEL");

      return;
    }

    // Priority 3: Temperature detection

    if (!isnan(temperature) &&
        temperature > TEMP_THRESHOLD) {

      startWarningCountdown("HIGH TEMPERATURE");

      return;
    }

    stopWarning();

    Serial.println("Status   : SAFE");
  }
}
