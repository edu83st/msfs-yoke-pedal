// Yoke Controller for Flight Simulator
// Uses a potentiometer on A0 to control left/right axis
//
// Hardware:
// - Potentiometer connected to A0 (left pin to GND, right pin to 5V, middle pin to A0)
// - Arduino Leonardo or Arduino Micro
//------------------------------------------------------------

#include "Joystick.h"

// Create Joystick with X-axis only
Joystick_ Joystick(JOYSTICK_DEFAULT_REPORT_ID, 
  JOYSTICK_TYPE_JOYSTICK, 0, 0,  // 0 buttons, 0 hat switches
  true, false, false,              // X axis only (no Y, no Z)
  false, false, false,             // No Rx, Ry, Rz
  false, false, false, false, false); // No rudder, throttle, accelerator, brake, steering

// Potentiometer settings
const int POTENTIOMETER_PIN = A0;
const int MIN_ANALOG_VALUE = 0;
const int MAX_ANALOG_VALUE = 1023;

// Joystick axis range
const int AXIS_MIN = -127;
const int AXIS_MAX = 127;

// Smoothing settings
const int NUM_READINGS = 10;
int readings[NUM_READINGS];
int readIndex = 0;
int total = 0;
int average = 0;

// Deadzone settings (optional - helps eliminate jitter near center)
const int DEADZONE_PERCENT = 2; // 2% deadzone around center

void setup() {
  // Initialize Serial communication
  Serial.begin(9600);
  Serial.println("Yoke Controller Starting...");
  Serial.println("Format: Raw Value | Smoothed | Axis Value");
  Serial.println("---------------------------------------");
  
  // Initialize the Joystick library
  Joystick.setXAxisRange(AXIS_MIN, AXIS_MAX);
  Joystick.begin();
  
  // Initialize smoothing array
  for (int i = 0; i < NUM_READINGS; i++) {
    readings[i] = 0;
  }
  
  // Configure LED for status indication
  pinMode(LED_BUILTIN, OUTPUT);
  digitalWrite(LED_BUILTIN, HIGH); // Turn on to indicate system is active
}

void loop() {
  // Read potentiometer value
  int rawValue = analogRead(POTENTIOMETER_PIN);
  
  // Apply smoothing (running average)
  total = total - readings[readIndex];
  readings[readIndex] = rawValue;
  total = total + readings[readIndex];
  readIndex = (readIndex + 1) % NUM_READINGS;
  average = total / NUM_READINGS;
  
  // Map potentiometer value to joystick axis range
  int axisValue = map(average, MIN_ANALOG_VALUE, MAX_ANALOG_VALUE, AXIS_MIN, AXIS_MAX);
  
  // Apply deadzone around center (optional)
  int deadzoneRange = (AXIS_MAX - AXIS_MIN) * DEADZONE_PERCENT / 100;
  if (abs(axisValue) < deadzoneRange) {
    axisValue = 0;
  }
  
  // Update joystick X-axis
  Joystick.setXAxis(axisValue);
  
  // Print values to Serial Monitor for debugging
  Serial.print("Raw: ");
  Serial.print(rawValue);
  Serial.print(" | Smoothed: ");
  Serial.print(average);
  Serial.print(" | Axis: ");
  Serial.println(axisValue);
  
  // Small delay to avoid overwhelming the USB bus and serial monitor
  delay(50);
}

