/*
 * Autonomous IR Flame Tracking and Directional Water Suppression System
 * -----------------------------------------------------------------------
 * An Arduino-based system that autonomously detects and tracks flames via
 * IR sensing, locks a servo-driven nozzle to the flame's position, and
 * activates a water pump for targeted suppression — minimizing collateral
 * damage over conventional sprinklers.
 *
 * Event    : Electroutsav 2025 (8th November 2025)
 * Dept     : SENSE, VIT Vellore
 * Subject  : BECE409E – Sensors Technology
 * Project ID: 25EUSBT2040HW
 *
 * Team Members:
 *   - Febin A S      (24BEC0394)
 *   - Aswin Menon    (24BEC0525)
 *   - Nidhi Ann Sijo (24BEC0407)
 *   - Sreshta Prasad (24BEC0272)
 *   - Abhikesh R     (24BEC0151)
 *
 * Guide: Dr. Zachariah C Alex
 *        Professor (Higher Academic Grade), SENSE
 * -----------------------------------------------------------------------
 * Pin Assignments:
 *   D11 - Flame Sensor (digital, active-LOW)
 *   D9  - Scanning Servo (pan)
 *   D10 - Nozzle Servo
 *   D8  - Relay (water pump)
 */

#include <Servo.h>

// ── Pin Definitions ──────────────────────────────────────────────
const int FLAME_PIN      = 11;
const int SCAN_SERVO_PIN = 9;
const int FAN_SERVO_PIN  = 10;
const int RELAY_PIN      = 8;

// ── Servo Objects ────────────────────────────────────────────────
Servo scanServo;
Servo fanServo;

// ── Scan Parameters ──────────────────────────────────────────────
const int PAN_MIN = 20;   // Leftmost scan angle  (degrees)
const int PAN_MAX = 160;  // Rightmost scan angle (degrees)

// ── State Variables ──────────────────────────────────────────────
int  flameThreshold = 100; // Reserved for analog threshold logic
int  scanAngle      = PAN_MIN;
int  scanDirection  = 1;   // +1 → PAN_MAX, -1 → PAN_MIN
bool flameDetected  = false;

// ────────────────────────────────────────────────────────────────
void setup() {
  Serial.begin(115200);

  scanServo.attach(SCAN_SERVO_PIN);
  fanServo.attach(FAN_SERVO_PIN);

  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, LOW); // Pump OFF at startup

  // Move servos to initial positions
  scanServo.write(scanAngle);
  fanServo.write((PAN_MIN + PAN_MAX) / 2); // Neutral centre

  Serial.println("Flame Tracking System Ready (UNO R4 Minima - Fan ON only on Flame)");
}

// ────────────────────────────────────────────────────────────────
void loop() {
  // Flame sensor is active-LOW; invert to get logical "detected"
  bool reading = !digitalRead(FLAME_PIN);

  if (reading) {
    // ── Flame detected ─────────────────────────────────────────
    flameDetected = true;

    Serial.print("Flame detected at ");
    Serial.print(scanAngle);
    Serial.print("° | Value: ");
    Serial.println(reading);

    fanServo.write(scanAngle);      // Aim nozzle at flame angle
    digitalWrite(RELAY_PIN, HIGH); // Pump ON
    Serial.println("Fan ON");

    delay(100);

  } else {
    // ── No flame – continue sweeping ───────────────────────────
    flameDetected = false;

    digitalWrite(RELAY_PIN, LOW);  // Pump OFF
    scanServo.write(scanAngle);

    delay(30);

    // Advance scan angle and reverse at boundaries
    scanAngle += scanDirection;
    if (scanAngle >= PAN_MAX || scanAngle <= PAN_MIN) {
      scanDirection = -scanDirection;
    }
  }
}
