# Microsoft Flight Simulator - Yoke and Pedal Controller

DIY Flight Yoke, Pedals, and Throttle Quadrant using Arduino Pro Micro (ATmega32u4) for Microsoft Flight Simulator 2024.

## 📋 Table of Contents

- [Hardware Overview](#-hardware-overview)
- [Pin Configuration](#-pin-configuration)
- [MSFS 2024 Control Mapping](#-msfs-2024-control-mapping)
- [Recommended Button Assignments](#-recommended-button-assignments)
- [Calibration](#-calibration)
- [Tutorials](#-tutorials)

---

## 🎮 Hardware Overview

### Control Layout

#### **Flight Yoke (Buttons 0-3)**

Located on the yoke handles:

- **Button 0** (Pin 2): Left thumb button - Top of yoke handle (NC)
- **Button 1** (Pin 3): Left index button - Back of yoke handle (NO)
- **Button 2** (Pin 4): Right thumb button - Top of yoke handle (NC)
- **Button 3** (Pin 5): Right index button - Back of yoke handle (NO)

#### **Control Box (Buttons 8-12 + Flaps + Throttle Quadrant)**

Located in a control box to the right of the yoke:

**Momentary Pushbuttons:**

- **Button 8** (Pin 6): Control box button 1 (NO)
- **Button 9** (Pin 7): Control box button 2 (NO)

**Toggle Switches:**

- **Button 10** (Pin 14): Toggle switch 1 (NO)
- **Button 11** (Pin 15): Toggle switch 2 (NO)
- **Button 12** (Pin 16): Toggle switch 3 (NO)

**Analog Controls:**

- **Throttle** (Pin A2): Engine power lever
- **Flaps** (Pin A10): Flaps position - Continuous analog potentiometer
- **Aux1** (Pin A3): Fuel Mixer (RxAxis) - Available for binding in MSFS
- **Aux2** (Pin A9): Elevator Trim Wheel

#### **Rudder Pedals**

- **JoystickZ** (Pin A8): Left/Right rudder pedals

#### **Yoke Axes**

- **JoystickX** (Pin A0): Roll (left/right rotation) - ±90°
- **JoystickY** (Pin A1): Pitch (push/pull) - ±20°

---

## 📌 Pin Configuration

### Analog Inputs (Potentiometers)

| Pin | Axis     | Function         | Range     | Physical Range    |
| --- | -------- | ---------------- | --------- | ----------------- |
| A0  | X-Axis   | Roll (Aileron)   | 0 → 965   | ±90° (180° total) |
| A1  | Y-Axis   | Pitch (Elevator) | 192 → 522 | ±20° (40° total)  |
| A8  | Z-Axis   | Yaw (Rudder)     | 143 → 735 | ±45° (90° total)  |
| A2  | Throttle | Engine Power     | 154 → 448 | 0° → 45°          |
| A10 | Rudder\* | Flaps            | 166 → 452 | Continuous range  |
| A3  | RxAxis   | Fuel Mixer       | 166 → 452 | ~30°              |
| A9  | RyAxis   | Elevator Trim    | 158 → 456 | ~30°              |

\* Note: The Rudder USB axis (A10) is used for Flaps. The Z-Axis (A8) is used for Yaw/Rudder pedals.

### Digital Inputs (Buttons & Switches)

| Button | Pin | Location             | Type | Wiring    |
| ------ | --- | -------------------- | ---- | --------- |
| 0      | 2   | Yoke - Left Thumb    | NC   | Pin → GND |
| 1      | 3   | Yoke - Left Index    | NO   | Pin → GND |
| 2      | 4   | Yoke - Right Thumb   | NC   | Pin → GND |
| 3      | 5   | Yoke - Right Index   | NO   | Pin → GND |
| 8      | 6   | Control Box Button 1 | NO   | Pin → GND |
| 9      | 7   | Control Box Button 2 | NO   | Pin → GND |
| 10     | 14  | Control Box Toggle 1 | NO   | Pin → GND |
| 11     | 15  | Control Box Toggle 2 | NO   | Pin → GND |
| 12     | 16  | Control Box Toggle 3 | NO   | Pin → GND |
| 13     | 1 (TXO) | Pedals - Brakes  | NO   | Pin → GND (shares the pedal pot's GND wire) |

**Note:** All buttons/switches use `INPUT_PULLUP` - connect one side to the pin, other side to GND.

### Flaps Potentiometer

The flaps control uses a **continuous linear potentiometer** on pin A10, providing smooth analog control of flaps position. Connect the potentiometer as follows:

**Wiring:**

- Pin 1 (or outer pin) → +5V
- Pin 2 (wiper/middle pin) → A10 (Arduino)
- Pin 3 (or other outer pin) → GND

**Calibration:** Adjust `AXIS_FLAPS_MIN` and `AXIS_FLAPS_MAX` in the code based on actual readings from Serial Monitor. The values may vary slightly due to potentiometer tolerances.

---

## 🎯 MSFS 2024 Control Mapping

### Primary Flight Controls

| Axis     | USB Axis | MSFS 2024 Binding |
| -------- | -------- | ----------------- |
| X-Axis   | X-Axis   | **AILERONS AXIS** |
| Y-Axis   | Y-Axis   | **ELEVATOR AXIS** |
| Z-Axis   | Z-Axis   | **RUDDER AXIS**   |
| Throttle | Throttle | **THROTTLE AXIS** |

### Auxiliary Controls

| Axis          | USB Axis   | MSFS 2024 Binding Options            |
| ------------- | ---------- | ------------------------------------ |
| Aux1 (RxAxis) | Rotation X | **FUEL MIXER AXIS** (Recommended)    |
| Aux2 (RyAxis) | Rotation Y | **ELEVATOR TRIM AXIS** (Recommended) |

### Flaps Controls

| Axis  | USB Axis | MSFS 2024 Binding |
| ----- | -------- | ----------------- |
| Flaps | Rudder\* | **FLAPS AXIS**    |

\* Note: The Rudder USB axis (A10) is used for Flaps control. The Z-Axis (A8) is used for Yaw/Rudder pedals.

**Note:** The flaps potentiometer provides continuous analog control. Bind the **Rudder axis** (which maps to A10) to **FLAPS AXIS** in MSFS for smooth, proportional flaps control.

---

## 🔘 Recommended Button Assignments

### Option 1: General Aviation (Cessna 172, Piper, etc.)

| Button | Location             | Recommended Function | MSFS Binding                        |
| ------ | -------------------- | -------------------- | ----------------------------------- |
| 0      | Yoke - Left Thumb    | Push-to-Talk (Radio) | `PUSH TO TALK`                      |
| 1      | Yoke - Left Index    | **Pause/ESC**        | `PAUSE` or `ESC` (Keyboard binding) |
| 2      | Yoke - Right Thumb   | Toggle View          | `COCKPIT VIEW` or `EXTERNAL VIEW`   |
| 3      | Yoke - Right Index   | Autopilot Disconnect | `TOGGLE AUTOPILOT MASTER`           |
| 8      | Control Box Button 1 | Landing Gear         | `GEAR UP/DOWN`                      |
| 9      | Control Box Button 2 | Parking Brake        | `TOGGLE PARKING BRAKE`              |
| 10     | Control Box Toggle 1 | Navigation Lights    | `TOGGLE NAV LIGHTS`                 |
| 11     | Control Box Toggle 2 | Landing Lights       | `TOGGLE LANDING LIGHTS`             |
| 12     | Control Box Toggle 3 | Beacon Lights        | `TOGGLE BEACON LIGHTS`              |

### Option 2: Commercial Aviation (Airbus, Boeing)

| Button | Location             | Recommended Function | MSFS Binding           |
| ------ | -------------------- | -------------------- | ---------------------- |
| 0      | Yoke - Left Thumb    | Autopilot Disconnect | `AP MASTER`            |
| 1      | Yoke - Left Index    | **Pause/ESC**        | `PAUSE` or `ESC`       |
| 2      | Yoke - Right Thumb   | Push-to-Talk         | `PUSH TO TALK`         |
| 3      | Yoke - Right Index   | Trim Reset           | `ELEVATOR TRIM SET 0`  |
| 8      | Control Box Button 1 | Landing Gear         | `GEAR UP/DOWN`         |
| 9      | Control Box Button 2 | Parking Brake        | `TOGGLE PARKING BRAKE` |
| 10     | Control Box Toggle 1 | APU                  | `TOGGLE APU`           |
| 11     | Control Box Toggle 2 | Strobe Lights        | `TOGGLE STROBE LIGHTS` |
| 12     | Control Box Toggle 3 | Taxi Lights          | `TOGGLE TAXI LIGHTS`   |

### Option 3: Combat/Aerobatic

| Button | Location             | Recommended Function | MSFS Binding           |
| ------ | -------------------- | -------------------- | ---------------------- |
| 0      | Yoke - Left Thumb    | Weapons Release      | Custom                 |
| 1      | Yoke - Left Index    | **Pause/ESC**        | `PAUSE`                |
| 2      | Yoke - Right Thumb   | Target Lock          | Custom                 |
| 3      | Yoke - Right Index   | Smoke On/Off         | Custom                 |
| 8      | Control Box Button 1 | Landing Gear         | `GEAR UP/DOWN`         |
| 9      | Control Box Button 2 | Parking Brake        | `TOGGLE PARKING BRAKE` |
| 10     | Control Box Toggle 1 | Master Arm           | Custom                 |
| 11     | Control Box Toggle 2 | Navigation Lights    | `TOGGLE NAV LIGHTS`    |
| 12     | Control Box Toggle 3 | Arresting Hook       | Custom                 |

---

## ⚙️ Calibration

### Step 1: Upload Code

1. Install [Arduino Joystick Library](https://github.com/MHeironimus/ArduinoJoystickLibrary)
2. Upload `arduino_micro/arduino_micro.ino` to your Pro Micro
3. Open Serial Monitor (9600 baud)

### Step 2: Verify Ranges

Move each control through its full range and observe Serial Monitor values:

```
JoystickX    JoystickY    JoystickZ
0            192          143       ← Minimum positions
482          357          439       ← Center positions
965          522          735       ← Maximum positions
```

### Step 3: Configure in MSFS 2024

1. **Open MSFS 2024**
2. Go to: `Options` → `Controls Options`
3. Select your device (appears as "Arduino Leonardo" or "Pro Micro")
4. Click on each axis and follow calibration wizard
5. Set sensitivity and dead zones:
   - **Roll/Pitch/Yaw:** 50-70% sensitivity, 2-5% deadzone
   - **Throttle:** 100% sensitivity, 0% deadzone
   - **Trim:** 50-80% sensitivity, 5-10% deadzone

### Step 4: Fine-tune Sensitivity

| Axis             | Recommended Sensitivity | Deadzone |
| ---------------- | ----------------------- | -------- |
| Ailerons (Roll)  | 60%                     | 3%       |
| Elevator (Pitch) | 65%                     | 3%       |
| Rudder (Yaw)     | 50%                     | 5%       |
| Throttle         | 100%                    | 0%       |
| Mixture          | 80%                     | 5%       |
| Trim             | 70%                     | 8%       |

---

## 🔧 Troubleshooting

### Issue: Axes jittering or noisy

**Solution:** Increase deadzone to 5-10% in MSFS settings

### Issue: Button not responding

**Solution:**

- Check wiring (button to pin, other side to GND)
- For NC buttons: verify they're correctly identified in code (buttons 1 & 3)

### Issue: Axis inverted

**Solution:** In MSFS, enable "Reverse Axis" for that control

### Issue: Limited range on an axis

**Solution:**

1. Open Serial Monitor and check actual min/max values
2. Update ranges in code:
   - Analog axes: Update `AXIS_X_MIN/MAX`, `AXIS_Y_MIN/MAX`, `AXIS_Z_MIN/MAX`, `AXIS_THROTTLE_MIN/MAX`, `AXIS_FLAPS_MIN/MAX`, `AXIS_AUX1_MIN/MAX`, `AXIS_AUX2_MIN/MAX`
3. Re-upload and recalibrate in MSFS

---

## 📚 Tutorials

### Hardware Build

- [DIY 3D Printed Flight Yoke for 2020 Microsoft Flight Simulator](https://www.youtube.com/watch?v=nO-lanEc5vM&t=54s)

### Arduino Setup

- [Arduino desde cero en Español - Capítulo 56 - Pro Micro (ATmega 32u4) Introducción, Drivers, HID](https://www.youtube.com/watch?v=9o_3I7us1yM)

### Library Installation

- [Arduino Joystick Library by MHeironimus](https://github.com/MHeironimus/ArduinoJoystickLibrary)

---

## 📝 Notes

- **Button Types:**

  - NO (Normally Open): Most common, circuit open when not pressed
  - NC (Normally Closed): Circuit closed when not pressed, opens when pressed
  - Buttons 0 & 2 are NC (yoke thumb buttons), all others are NO

- **Pro Micro Pins:**

  - Pins 8 and 9 are shared with A8 and A9 (cannot use for both buttons and analog)
  - Currently used: 1, 2, 3, 4, 5, 6, 7, 14, 15, 16 (digital), A0, A1, A2, A3, A8, A9, A10 (analog)
  - Available pins for expansion: 10, A6, A7 (3 pins remaining: 1 digital + 2 analog)
  - Total buttons/switches: 9 physical buttons (0-3, 8-12)
  - **Pin A3 (Aux1/RxAxis):** Available as full analog axis for Fuel Mixer binding in MSFS
  - **Pin A10:** Used for flaps continuous analog potentiometer (Rudder axis)

- **USB HID Device:**
  - Pro Micro appears as "Arduino Leonardo" in Windows
  - No drivers needed on Windows 10/11
  - Recognized as standard USB game controller

---

## 🛠️ Hardware Requirements

- **Microcontroller:** Pro Micro ATmega32u4 (5V, 16MHz)
- **Potentiometers:** 7x 10kΩ linear potentiometers (X, Y, Z, Throttle, Flaps, Aux1, Aux2)
- **Momentary Pushbuttons:** 6x momentary switches (2x NC for yoke thumbs, 2x NO for yoke index, 2x NO for control box)
- **Toggle Switches:** 3x SPST or SPDT toggle switches (ON-OFF or ON-ON)
- **Wiring:** 22 AWG wire, heat shrink tubing
- **USB Cable:** Micro-USB cable

---

## 📄 License

This project is open source. Feel free to modify and adapt to your needs.

---

**Happy Flying! ✈️**
