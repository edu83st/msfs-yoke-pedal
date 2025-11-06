// Requires Arduino Joystick Library https://github.com/MHeironimus/ArduinoJoystickLibrary
#include <Joystick.h>

Joystick_ Joystick;

// Analog input values
// Flight control axes:
//   X-Axis (A0) -> Roll / Aileron (left/right tilt) - Yoke rotation
//   Y-Axis (A1) -> Pitch / Elevator (nose up/down) - Yoke push/pull
//   Z-Axis (A8) -> Yaw / Rudder (nose left/right) - Pedals
//   Throttle (A2) -> Engine power - Throttle lever in control box
//   Aux1 (A9) -> Mixture or Propeller Pitch - Control box
//   Aux2 (A3) -> Elevator Trim - Trim wheel in control box
int JoystickX;
int JoystickY;
int JoystickZ;
int Throttle;
int Rudder;
int Aux1;
int Aux2;

// Button and Toggle Switch state tracking
// Button connections:
//   YOKE BUTTONS (mounted on yoke handles):
//   Button 0  -> Pin 2  (NC) - Left thumb button (top of yoke)
//   Button 1  -> Pin 3  (NO) - Left index button (back of yoke)
//   Button 2  -> Pin 4  (NC) - Right thumb button (top of yoke)
//   Button 3  -> Pin 5  (NO) - Right index button (back of yoke)
//   
//   CONTROL BOX BUTTONS (momentary pushbuttons):
//   Button 4  -> Pin 6  (NO) - Control box button 1
//   Button 5  -> Pin 7  (NO) - Control box button 2
//   Button 6  -> Pin 10 (NO) - Control box button 3
//   Button 7  -> Pin 16 (NO) - Control box button 4
//
//   CONTROL BOX TOGGLE SWITCHES (on/off switches):
//   Button 8  -> Pin 14 (NO) - Toggle switch 1 (MISO)
//   Button 9  -> Pin 15 (NO) - Toggle switch 2 (SCK)
//   Button 10 -> Pin A6 (NO) - Toggle switch 3 (D4)
//
// Wiring: Connect one side of each button/switch to the pin, other side to GND
// Note: Pins 8/9 are NOT used (shared with A8/A9 for potentiometers)
const int NUM_BUTTONS = 11;
const int buttonPins[NUM_BUTTONS] = {2, 3, 4, 5, 6, 7, 10, 16, 14, 15, A6};
const bool buttonIsNC[NUM_BUTTONS] = {true, false, true, false, false, false, false, false, false, false, false}; // true = NC, false = NO
int lastButtonState[NUM_BUTTONS] = {0};

// Function to read and update a button state
// Handles both NO (Normally Open) and NC (Normally Closed) buttons
void readButton(int buttonIndex) {
  int rawState = digitalRead(buttonPins[buttonIndex]);
  // Logic explanation with INPUT_PULLUP:
  //   NO buttons: Not pressed=HIGH, Pressed=LOW → Need to invert (!)
  //   NC buttons: Not pressed=LOW, Pressed=HIGH → Don't invert
  int currentState = buttonIsNC[buttonIndex] ? rawState : !rawState;
  if (currentState != lastButtonState[buttonIndex]) {
    Joystick.setButton(buttonIndex, currentState);
    lastButtonState[buttonIndex] = currentState;
  }
}

void setup() {
  Serial.begin(9600);
  
  // Configure button pins with internal pullup resistors
  for (int i = 0; i < NUM_BUTTONS; i++) {
    pinMode(buttonPins[i], INPUT_PULLUP);
  }
  
  // Initialize Joystick Library
  Joystick.begin();
  Joystick.setXAxisRange(0, 965);        // Roll: ±90° (180° total) - Rotación lateral del yoke
  Joystick.setYAxisRange(192, 522);      // Pitch: ±20° (40° total) - Empujar/jalar yoke
  Joystick.setZAxisRange(143, 735);      // Yaw: ±45° (90° total) - Pedales de timón
  Joystick.setRxAxisRange(158, 456);     // Aux1: ~30° - Control auxiliar 1
  Joystick.setRyAxisRange(158, 456);     // Aux2: ~30° - Control auxiliar 2
  Joystick.setThrottleRange(154, 448);   // Throttle: 0° a ~45° - Palanca de potencia
}

void loop() {
  // Read analog joystick values
  JoystickX = analogRead(A0);
  JoystickY = analogRead(A1);
  JoystickZ = analogRead(A8);
  Throttle = analogRead(A2);
  Aux1 = analogRead(A9);
  Aux2 = analogRead(A3);
  
  // Debug output
  Serial.print(JoystickX);
  Serial.print("   ");
  Serial.print(JoystickY);
  Serial.print("   ");
  Serial.println(JoystickZ);

  // Read all button switches
  for (int i = 0; i < NUM_BUTTONS; i++) {
    readButton(i);
  }

  // Output control values to joystick
  Joystick.setXAxis(JoystickX);
  Joystick.setYAxis(JoystickY);
  Joystick.setZAxis(JoystickZ);
  Joystick.setThrottle(Throttle);
  Joystick.setRxAxis(Aux1);
  Joystick.setRyAxis(Aux2);
  Joystick.sendState();
} 
