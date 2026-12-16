
#include <ESP8266WiFi.h>
#include <KiwisIoT.h>

// WiFi Configuration
const char* ssid = "wifi name";
const char* password = "wifipassword";

// KiwisIoT Dashboard ID
const char* topic = "dash_ID";

// KiwisIoT Object
KiwisIoT kiwis(ssid, password, topic);

// HC-SR04 Pins
#define TRIG_PIN D1
#define ECHO_PIN D2

// LED Pins
#define GREEN_LED D5
#define YELLOW_LED D6
#define RED_LED D7

// Buzzer Pin
#define BUZZER D0

// Dam depth in centimeters
// Change this according to your dam model.
const float DAM_DEPTH_CM = 300.0;

// Water level thresholds
const float MEDIUM_LEVEL = 50.0;
const float HIGH_LEVEL = 80.0;
const float CRITICAL_LEVEL = 95.0;

// Variables
float distanceCM = 0;
float waterLevelCM = 0;
float waterPercentage = 0;

String previousStatus = "";

unsigned long lastSendTime = 0;
const unsigned long SEND_INTERVAL = 5000;

// Read ultrasonic sensor
float readDistance() {

  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(5);

  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);

  digitalWrite(TRIG_PIN, LOW);

  unsigned long duration = pulseIn(ECHO_PIN, HIGH, 40000);

  if (duration == 0) {
    return -1;
  }

  float distance = duration * 0.0343 / 2.0;

  return distance;
}

// Turn off all LEDs
void turnOffLEDs() {
  digitalWrite(GREEN_LED, LOW);
  digitalWrite(YELLOW_LED, LOW);
  digitalWrite(RED_LED, LOW);
}

// Update indicators
void updateIndicators(float percentage) {

  turnOffLEDs();

  if (percentage < MEDIUM_LEVEL) {

    digitalWrite(GREEN_LED, HIGH);
    digitalWrite(BUZZER, LOW);

  }
  else if (percentage < HIGH_LEVEL) {

    digitalWrite(YELLOW_LED, HIGH);
    digitalWrite(BUZZER, LOW);

  }
  else if (percentage < CRITICAL_LEVEL) {

    digitalWrite(RED_LED, HIGH);
    digitalWrite(BUZZER, LOW);

  }
  else {

    digitalWrite(RED_LED, HIGH);
    digitalWrite(BUZZER, HIGH);

  }
}

// Determine water status
String getWaterStatus(float percentage) {

  if (percentage < MEDIUM_LEVEL) {
    return "NORMAL";
  }
  else if (percentage < HIGH_LEVEL) {
    return "MEDIUM";
  }
  else if (percentage < CRITICAL_LEVEL) {
    return "HIGH";
  }
  else {
    return "CRITICAL";
  }
}

void setup() {

  Serial.begin(115200);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  pinMode(GREEN_LED, OUTPUT);
  pinMode(YELLOW_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);

  pinMode(BUZZER, OUTPUT);

  turnOffLEDs();
  digitalWrite(BUZZER, LOW);

  Serial.println();
  Serial.println("SMART DAM WATER LEVEL MONITORING");
  Serial.println("--------------------------------");

  // Start KiwisIoT
  kiwis.begin();

  Serial.println("System Started");
}

void loop() {

  // Maintain KiwisIoT connection
  kiwis.run();

  // Read sensor
  distanceCM = readDistance();

  if (distanceCM < 0) {

    Serial.println("ERROR: NO ECHO RECEIVED");

    delay(1000);
    return;
  }

  // Calculate water level
  waterLevelCM = DAM_DEPTH_CM - distanceCM;

  // Limit water level
  waterLevelCM = constrain(waterLevelCM, 0, DAM_DEPTH_CM);

  // Calculate percentage
  waterPercentage = (waterLevelCM / DAM_DEPTH_CM) * 100.0;

  // Determine status
  String status = getWaterStatus(waterPercentage);

  // Update LEDs and buzzer
  updateIndicators(waterPercentage);

  // Serial Monitor Output
  Serial.println();
  Serial.println("------ DAM WATER MONITOR ------");

  Serial.print("Sensor Distance: ");
  Serial.print(distanceCM);
  Serial.println(" cm");

  Serial.print("Water Level: ");
  Serial.print(waterLevelCM);
  Serial.println(" cm");

  Serial.print("Water Percentage: ");
  Serial.print(waterPercentage);
  Serial.println(" %");

  Serial.print("Water Status: ");
  Serial.println(status);

  if (status != previousStatus) {
    Serial.println("WATER LEVEL STATUS CHANGED!");
    previousStatus = status;
  }

  // Send data every 5 seconds
  if (millis() - lastSendTime >= SEND_INTERVAL) {

    lastSendTime = millis();

    kiwis.send("0", String(waterLevelCM, 2));
    kiwis.send("1", String(waterPercentage, 2));
    kiwis.send("2", String(distanceCM, 2));

    Serial.println("Data sent to KiwisIoT");
  }

  delay(500);
}
