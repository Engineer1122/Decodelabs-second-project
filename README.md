# ESP32 Automated Irrigation Controller (Actuator Logic)

A closed-loop irrigation automation system built on the ESP32, simulating real-time soil moisture sensing and automatic pump control with hysteresis-based logic. Developed as **Project 2** of my IoT Internship at Decode Labs (Batch 2026).

🔗 **Live Simulation:** [Wokwi Project](https://wokwi.com/projects/470540700983310337)

## Overview

Unlike Project 1 (passive environmental monitoring), this project implements **closed-loop automation** — the system doesn't just read data, it acts on it. It reads analog soil moisture input, processes it through noise filtering and threshold logic, and automatically switches an actuator (relay/pump) on or off in response, with built-in protection against relay chattering.

## Simulation Note

Wokwi's component library doesn't include a physical soil moisture sensor or relay/pump module, so the following substitutions were used — a standard practice for simulating industrial actuator logic:

- **Potentiometer** → simulates the soil moisture sensor's variable analog voltage output
- **LED** → simulates the relay-driven water pump (ON = pump running, OFF = pump stopped)

All ADC processing, filtering, and control logic is written exactly as it would run on real hardware — only the physical I/O representation differs.

## Hardware Used

| Component            | Role                                      |
|-----------------------|--------------------------------------------|
| ESP32 Dev Board        | Main microcontroller                      |
| Potentiometer          | Simulated soil moisture sensor (analog input, GPIO34) |
| LED + resistor         | Simulated relay/pump output (digital output, GPIO26) |
| 16x2 I2C LCD           | Live moisture % and pump status display (I2C address 0x27) |

## Features

- **EMA (Exponential Moving Average) filtering** — smooths noisy raw ADC readings caused by ESP32's internal switching noise, using a configurable smoothing factor (α = 0.2)
- **Normalization** — maps raw ADC values to a 0–100% moisture scale using `map()`, safely clamped with `constrain()` to prevent out-of-range values
- **Hysteresis (dual-threshold) control** — turns the pump ON below 30% moisture and OFF above 45%, holding its previous state in the 30–45% deadband to prevent rapid relay cycling ("chattering")
- **Safe boot sequence** — pump output is forced OFF *before* the pin is configured as an output, preventing accidental activation during ESP32 boot/reset
- **Live dual-line LCD display** — shows moisture percentage and pump status simultaneously
- **Non-blocking sampling** — uses `millis()` timing (1-second interval) instead of `delay()`

## Circuit Connections

**Potentiometer (soil moisture sensor simulation):**
- VCC → 3V3
- GND → GND
- Wiper (SIG) → GPIO34

**LED (relay/pump simulation):**
- Anode → 220Ω resistor → GPIO26
- Cathode → GND

**I2C LCD1602:**
- VCC → 5V
- GND → GND
- SDA → GPIO21
- SCL → GPIO22

## Calibration

Before running, calibrate the ADC range to match your potentiometer's actual min/max readings (observed via Serial Monitor):

```cpp
#define ADC_DRY   4095   // Raw ADC value at "fully dry" (pot at max)
#define ADC_WET   0      // Raw ADC value at "fully wet" (pot at min)
```

## Libraries Required

- `Wire.h` (built-in)
- `LiquidCrystal_I2C`

## How to Run

**Option 1 — Simulate on Wokwi:**
1. Open the [Wokwi project link](https://wokwi.com/projects/470540700983310337)
2. Click the green ▶️ Play button to start the simulation
3. Turn the potentiometer to simulate changing soil moisture and observe the LED/LCD respond

**Option 2 — Run on real hardware:**
1. Wire the components as described above (swap potentiometer for a real capacitive soil moisture sensor, and LED for a relay module + pump)
2. Install required libraries via Arduino IDE Library Manager
3. Upload `sketch.ino` to your ESP32
4. Open Serial Monitor at 115200 baud to view live readings

## Files

- `sketch.ino` — main firmware code
- `diagram.json` — circuit diagram (Wokwi format)
- `libraries.txt` — required library dependencies

## Author

Abdullah — Computer Systems Engineering graduate, IoT Intern at Decode Labs
