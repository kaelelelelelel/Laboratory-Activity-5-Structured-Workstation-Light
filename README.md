# Laboratory Activity 5: Structured Workstation Light

## 1. Circuit Diagram & Input/Output Identification

### Hardware Pin Mapping & Signal Roles
| Component | Signal Type & Role | ESP32 Pin | Wiring Connections |
| :--- | :--- | :--- | :--- |
| **Potentiometer** | Analog Input (Brightness Level) | **`GPIO 34` (`P34`)** | Outer pins to `3V3` and `GND`; middle wiper to `GPIO 34` |
| **Push Button** | Digital Input (Enable Gate) | **`GPIO 18` (`P18`)** | One leg to `GPIO 18`; diagonally opposite leg to `GND` (internal `INPUT_PULLUP`) |
| **LED 1 (Main Light)** | PWM Output (Channel 1) | **`GPIO 19` (`P19`)** | `GPIO 19` → `220Ω/330Ω` resistor → LED 1 anode (`+`); cathode (`-`) to `GND` |
| **LED 2 (Secondary Light)** | PWM Output (Channel 2) | **`GPIO 23` (`P23`)** | `GPIO 23` → `220Ω/330Ω` resistor → LED 2 anode (`+`); cathode (`-`) to `GND` |

### Circuit Block Diagram
```text
        [ INPUTS ]                         [ ESP32D ]                        [ OUTPUTS ]
  
  3V3 ──[ Potentiometer ]── GND
               │ (Wiper)
               └──────────────────────► GPIO 34 (ADC Input)
                                                                     ┌──► GPIO 19 ──► [220Ω] ──► (LED 1+) ──► GND
  GND ──[  Push Button  ]─────────────► GPIO 18 (INPUT_PULLUP)       └──► GPIO 23 ──► [220Ω] ──► (LED 2+) ──► GND
```

---

## 2. Explanation of Program Elements

* **Constants (`const uint8_t` / `const int`):** Fixed values defined at the top of the sketch for hardware pin assignments (`POT_PIN = 34`, `BUTTON_PIN = 18`, `LED1_PIN = 19`, `LED2_PIN = 23`) and scaling boundaries (`ADC_MIN = 0`, `ADC_MAX = 4095`, `DUTY_MIN = 0`, `DUTY_MAX = 255`). Using constants prevents accidental modification during runtime and makes pin or range changes easy to maintain in one place.
* **Boolean State (`bool isEnabled`):** Represents the binary safety-gate condition of the workstation light (`true` when the active-LOW button reads `LOW`, `false` when released). During the processing stage, `isEnabled` acts as a gate: when `false`, `targetDuty` is forced to `0` regardless of the knob's position; when `true`, brightness scaling is permitted.
* **Numeric Readings (`int rawKnob`, `int targetDuty`):** `rawKnob` stores the 12-bit integer sampled from the potentiometer (`0` to `4095`). The helper function `scaleToDuty(int raw)` clamps that reading and maps it linearly into `targetDuty` (`0` to `255`), which sets the 8-bit PWM duty cycle applied simultaneously to both LED outputs.

---

## 3. Expected vs. Observed Behavior Table

*Note: Arduino's integer `map()` function truncates fractional remainders (`(2047 * 255) / 4095 = 127.46 → 127`), which matches the observed middle reading.*

| Test Case / Knob Position | Button State | Raw ADC (`GPIO 34`) | Expected PWM Duty (`0–255`) | Observed PWM Duty (`0–255`) | Expected Output Behavior | Observed Output Behavior |
| :--- | :--- | :---: | :---: | :---: | :--- | :--- |
| **1. Reset (Button Released)** | Released (`HIGH`) | `0`–`4095` | `0` | `0` | Both LEDs remain completely off upon reset | Both LEDs remained completely off |
| **2. Rotate Knob While Released** | Released (`HIGH`) | `0` → `4095` | `0` (Locked) | `0` | Rotating knob changes raw ADC but LEDs stay off | Raw ADC changed; PWM stayed `0` and both LEDs stayed off |
| **3. Low Knob Position (Held)** | Held (`LOW`) | `0` | `0` | `0` | Both LEDs off (`0%` duty cycle) | Both LEDs off |
| **4. Middle Knob Position (Held)** | Held (`LOW`) | `2047` | `127` | `127` | Both LEDs at ~50% medium brightness | Both LEDs lit evenly at medium brightness |
| **5. High Knob Position (Held)** | Held (`LOW`) | `4095` | `255` | `255` | Both LEDs at 100% full brightness | Both LEDs lit at full brightness |
| **6. Release Button (Knob High)** | Released (`HIGH`) | `4095` | `0` | `0` | Both LEDs immediately turn off when button is released | Both LEDs immediately shut off upon release |

---
