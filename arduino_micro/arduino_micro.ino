// Requires Arduino Joystick Library https://github.com/MHeironimus/ArduinoJoystickLibrary
#include <Joystick.h>

Joystick_ Joystick;

// Analog input values
// Flight control axes:
//   X-Axis (A0) -> Roll / Aileron (left/right tilt) - Yoke rotation
//   Y-Axis (A1) -> Pitch / Elevator (nose up/down) - Yoke push/pull
//   Z-Axis (A8) -> Yaw / Rudder (nose left/right) - Pedals
//   Throttle (A2) -> Engine power - Throttle lever in control box
//   Aux1 (A3) -> Flaps (analog axis - continuous control) - Control box
//   Aux2 (A9) -> Elevator Trim - Trim wheel in control box
//   A10 -> DISABLED (not used)
// Raw analog readings
int JoystickX;
int JoystickY;
int JoystickZ;
int Throttle;
int Rudder;
int Aux2;

// Smoothed analog values (using exponential smoothing filter)
int JoystickX_smooth;
int JoystickY_smooth;
int JoystickZ_smooth;
int Throttle_smooth;
int Flaps_smooth;
int Aux2_smooth;

// Smoothing factor (0.0 to 1.0)
// Lower values = more smoothing (more stable, less responsive)
// Higher values = less smoothing (more responsive, less stable)
// Recommended: 0.1-0.3 for very smooth, 0.4-0.6 for balanced, 0.7-0.9 for responsive
const float SMOOTHING_ALPHA = 0.15;  // Good balance for reducing noise while maintaining responsiveness
const float SMOOTHING_ALPHA_Z = 0.08;  // Increased smoothing for Z axis (pedals) - more stable, reduces oscillations

// Analog axis range configuration (min, max)
// Adjust these values based on your potentiometer readings
const int AXIS_X_MIN = 0;
const int AXIS_X_MAX = 965;        // Roll: ±90° (180° total) - Rotación lateral del yoke

const int AXIS_Y_MIN = 0;
const int AXIS_Y_MAX = 850;        // Pitch: Centro=350, Max=808 - Empujar/jalar yoke

const int AXIS_Z_MIN = 143;
const int AXIS_Z_MAX = 735;        // Yaw: ±45° (90° total) - Pedales de timón

const int AXIS_THROTTLE_MIN = 154;
const int AXIS_THROTTLE_MAX = 448; // Throttle: 0° a ~45° - Palanca de potencia

const int AXIS_AUX1_MIN = 158;
const int AXIS_AUX1_MAX = 456;     // Aux1: ~30° - Control auxiliar 1

const int AXIS_AUX2_MIN = 158;
const int AXIS_AUX2_MAX = 456;     // Aux2: ~30° - Control auxiliar 2

// Flaps analog axis (using potentiometer on A3/AUX1)
// Continuous analog control - sends smoothed potentiometer value as flap axis
const int FLAPS_PIN = A3;  // Using AUX1 potentiometer

// Button and Toggle Switch state tracking
// Physical button connections:
//   YOKE BUTTONS (mounted on yoke handles):
//   Button 0  -> Pin 2  (NC) - Left thumb button (top of yoke)
//   Button 1  -> Pin 3  (NO) - Left index button (back of yoke)
//   Button 2  -> Pin 4  (NC) - Right thumb button (top of yoke)
//   Button 3  -> Pin 5  (NO) - Right index button (back of yoke)
//
//   CONTROL BOX BUTTONS (momentary pushbuttons):
//   Button 8  -> Pin 6  (NO) - Control box button 1
//   Button 9  -> Pin 7  (NO) - Control box button 2
//
//   CONTROL BOX TOGGLE SWITCHES (on/off switches):
//   Button 10 -> Pin 14 (NO) - Toggle switch 1 (MISO)
//   Button 11 -> Pin 15 (NO) - Toggle switch 2 (SCK)
//   Button 12 -> Pin 16 (NO) - Toggle switch 3 (MOSI)
//
// Wiring: Connect one side of each button/switch to the pin, other side to GND
// Note: Pins 8/9 are NOT used (shared with A8/A9 for potentiometers)
const int NUM_BUTTONS = 9;  // Physical buttons (0-3, 8-12)
const int buttonPins[NUM_BUTTONS] = {2, 3, 4, 5, 6, 7, 14, 15, 16};
const int buttonMapping[NUM_BUTTONS] = {0, 1, 2, 3, 8, 9, 10, 11, 12};  // Map to correct button numbers
const bool buttonIsNC[NUM_BUTTONS] = {true, false, true, false, false, false, false, false, false}; // true = NC, false = NO
int lastButtonState[NUM_BUTTONS] = {0};
int currentButtonStates[13] = {0};  // Track all button states (0-3, 8-12) for debug output

// Debug output timing
const unsigned long DEBUG_INTERVAL = 100;  // Print every 100 milliseconds
unsigned long lastDebugTime = 0;

// Exponential smoothing filter function
// Applies smoothing to reduce noise and oscillations in analog readings
int smoothValue(int rawValue, int previousSmooth, float alpha) {
  // Clamp raw value to valid analog range (0-1023)
  if (rawValue < 0) rawValue = 0;
  if (rawValue > 1023) rawValue = 1023;
  if (previousSmooth < 0) previousSmooth = 0;
  if (previousSmooth > 1023) previousSmooth = 1023;
  
  // Formula: smoothed = alpha * raw + (1 - alpha) * previous_smoothed
  // Using integer arithmetic for efficiency: multiply by 1000 to preserve precision
  // Use long to prevent overflow during calculation
  long alphaInt = (long)(alpha * 1000);
  long smoothed = (alphaInt * (long)rawValue + (1000L - alphaInt) * (long)previousSmooth) / 1000L;
  
  // Clamp result to valid range
  if (smoothed < 0) smoothed = 0;
  if (smoothed > 1023) smoothed = 1023;
  
  return (int)smoothed;
}

// Helper function to print a label and value with fixed total width
void printLabelValue(const char* label, int value, int totalWidth) {
  String output = String(label) + String(value);
  int padding = totalWidth - output.length();
  Serial.print(output);
  for (int i = 0; i < padding; i++) {
    Serial.print(" ");
  }
}

// Function to read and update a button state
// Handles both NO (Normally Open) and NC (Normally Closed) buttons
void readButton(int buttonIndex) {
  int rawState = digitalRead(buttonPins[buttonIndex]);
  // Logic explanation with INPUT_PULLUP:
  //   NO buttons: Not pressed=HIGH, Pressed=LOW → Need to invert (!)
  //   NC buttons: Not pressed=LOW, Pressed=HIGH → Don't invert
  int currentState = buttonIsNC[buttonIndex] ? rawState : !rawState;
  int buttonNumber = buttonMapping[buttonIndex];
  currentButtonStates[buttonNumber] = currentState;  // Update state tracking
  if (currentState != lastButtonState[buttonIndex]) {
    Joystick.setButton(buttonNumber, currentState);  // Use mapped button number
    lastButtonState[buttonIndex] = currentState;
  }
}


void setup() {
  Serial.begin(9600);
  
  // Configure button pins with internal pullup resistors
  for (int i = 0; i < NUM_BUTTONS; i++) {
    pinMode(buttonPins[i], INPUT_PULLUP);
  }
  
  // Configure flaps potentiometer pin as analog input (A3/AUX1)
  pinMode(FLAPS_PIN, INPUT);
  
  // Note: A10 is disabled/not used
  
  // Initialize smoothed values with averaged readings to avoid initial jump
  // Take multiple readings and average them for stable initial values
  const int INIT_READINGS = 10;
  long sumX = 0, sumY = 0, sumZ = 0, sumThrottle = 0, sumFlaps = 0, sumAux2 = 0;
  
  for (int i = 0; i < INIT_READINGS; i++) {
    sumX += analogRead(A0);
    sumY += analogRead(A1);
    sumZ += analogRead(A8);
    sumThrottle += analogRead(A2);
    sumFlaps += analogRead(FLAPS_PIN);
    sumAux2 += analogRead(A9);
    delay(10);  // Small delay between readings
  }
  
  JoystickX_smooth = sumX / INIT_READINGS;
  JoystickY_smooth = sumY / INIT_READINGS;
  JoystickZ_smooth = sumZ / INIT_READINGS;
  Throttle_smooth = sumThrottle / INIT_READINGS;
  Flaps_smooth = sumFlaps / INIT_READINGS;
  Aux2_smooth = sumAux2 / INIT_READINGS;
  
  // Initialize Joystick Library
  Joystick.begin();
  Joystick.setXAxisRange(AXIS_X_MIN, AXIS_X_MAX);
  Joystick.setYAxisRange(AXIS_Y_MIN, AXIS_Y_MAX);
  Joystick.setZAxisRange(AXIS_Z_MIN, AXIS_Z_MAX);
  Joystick.setThrottleRange(AXIS_THROTTLE_MIN, AXIS_THROTTLE_MAX);
  Joystick.setRzAxisRange(AXIS_AUX1_MIN, AXIS_AUX1_MAX);  // Flaps axis (RzAxis)
  Joystick.setRyAxisRange(AXIS_AUX2_MIN, AXIS_AUX2_MAX);
}

void loop() {
  // Read raw analog joystick values
  JoystickX = analogRead(A0);
  JoystickY = analogRead(A1);
  JoystickZ = analogRead(A8);
  Throttle = analogRead(A2);
  int FlapsRaw = analogRead(FLAPS_PIN);  // Flaps analog axis (A3/AUX1)
  Aux2 = analogRead(A9);
  
  // Apply exponential smoothing filter to reduce noise and oscillations
  JoystickX_smooth = smoothValue(JoystickX, JoystickX_smooth, SMOOTHING_ALPHA);
  JoystickY_smooth = smoothValue(JoystickY, JoystickY_smooth, SMOOTHING_ALPHA);
  JoystickZ_smooth = smoothValue(JoystickZ, JoystickZ_smooth, SMOOTHING_ALPHA_Z);  // Increased smoothing for Z axis
  Throttle_smooth = smoothValue(Throttle, Throttle_smooth, SMOOTHING_ALPHA);
  Flaps_smooth = smoothValue(FlapsRaw, Flaps_smooth, SMOOTHING_ALPHA);
  Aux2_smooth = smoothValue(Aux2, Aux2_smooth, SMOOTHING_ALPHA);
  
  // Read all button switches
  for (int i = 0; i < NUM_BUTTONS; i++) {
    readButton(i);
  }

  // Debug output (print every 100ms)
  unsigned long currentTime = millis();
  if (currentTime - lastDebugTime >= DEBUG_INTERVAL) {
    // Print each column with label and value, fixed width for alignment
    // Show smoothed values (raw values shown for debugging if needed)
    Serial.print("Raw: X="); Serial.print(JoystickX); Serial.print(" Y="); Serial.print(JoystickY); Serial.print(" Z="); Serial.print(JoystickZ);
    Serial.print(" | Smooth: ");
    printLabelValue("X:", JoystickX_smooth, 8);
    printLabelValue("Y:", JoystickY_smooth, 8);
    printLabelValue("Z:", JoystickZ_smooth, 8);
    printLabelValue("Throttle:", Throttle_smooth, 12);
    printLabelValue("Flaps:", Flaps_smooth, 10);
    printLabelValue("Aux2:", Aux2_smooth, 10);
    Serial.print("Btns:");
    // Print all button states (0-3, 8-12)
    for (int i = 0; i <= 12; i++) {
      Serial.print(currentButtonStates[i] ? "1" : "0");
    }
    Serial.println();
    lastDebugTime = currentTime;
  }

  // Output smoothed control values to joystick
  // Invert Y and Z axes: inverted = max + min - original
  Joystick.setXAxis(JoystickX_smooth);
  Joystick.setYAxis(AXIS_Y_MAX + AXIS_Y_MIN - JoystickY_smooth);  // Inverted Y axis
  Joystick.setZAxis(AXIS_Z_MAX + AXIS_Z_MIN - JoystickZ_smooth);  // Inverted Z axis (smoothed)
  Joystick.setThrottle(Throttle_smooth);
  Joystick.setRzAxis(Flaps_smooth);  // Flaps analog axis (A3/AUX1) - smoothed
  Joystick.setRyAxis(Aux2_smooth);   // Elevator Trim (A9/AUX2) - smoothed
  Joystick.sendState();
} 
