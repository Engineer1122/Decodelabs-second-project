/*
  Project 2: Automated Irrigation Controller (Actuator Logic)
  Decode Labs IoT Internship - Batch 2026

  Simulates a closed-loop soil moisture irrigation system.
  - Potentiometer simulates the soil moisture sensor (analog input)
  - LED simulates the relay-driven water pump (digital output)
  - I2C LCD1602 displays live moisture % and pump status

  Key concepts implemented:
  - EMA (Exponential Moving Average) filtering to smooth noisy ADC readings
  - Normalization + constrain() to safely map raw ADC to 0-100%
  - Hysteresis (dual-threshold) logic to prevent relay chattering
  - Safe active-LOW-style boot sequence (pump forced OFF before pinMode)
*/

#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// ---------- Pin Definitions ----------
#define MOISTURE_PIN   34   // Potentiometer wiper (simulated soil sensor)
#define PUMP_PIN       26   // LED through resistor (simulated relay/pump)

// ---------- Calibration Anchors ----------
// Adjust these based on your potentiometer's raw ADC range in Wokwi
#define ADC_DRY        4095   // Raw ADC value when "fully dry" (pot at max)
#define ADC_WET        0      // Raw ADC value when "fully wet" (pot at min)

// ---------- Hysteresis Thresholds ----------
#define THRESHOLD_ON   30     // Turn pump ON when moisture < 30%
#define THRESHOLD_OFF  45     // Turn pump OFF when moisture > 45%

// ---------- EMA Filter Settings ----------
#define EMA_ALPHA      0.2    // Smoothing factor (0.1 - 0.3 recommended)

// ---------- Timing ----------
#define SAMPLE_INTERVAL 1000  // Read sensor every 1 second

LiquidCrystal_I2C lcd(0x27, 16, 2);

float emaValue = -1;      // Holds the filtered raw ADC value (-1 = uninitialized)
bool pumpState = false;   // false = OFF, true = ON
unsigned long lastSampleTime = 0;

void setup() {
  Serial.begin(115200);

  // --- Safe boot sequence: force pump OFF before enabling the pin ---
  digitalWrite(PUMP_PIN, LOW);   // Ensure LED/relay starts OFF
  pinMode(PUMP_PIN, OUTPUT);

  pinMode(MOISTURE_PIN, INPUT);

  // --- LCD init ---
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Irrigation Ctrl");
  lcd.setCursor(0, 1);
  lcd.print("Decode Labs 2026");
  delay(2000);
  lcd.clear();
}

void loop() {
  unsigned long currentMillis = millis();

  if (currentMillis - lastSampleTime >= SAMPLE_INTERVAL) {
    lastSampleTime = currentMillis;

    int rawADC = analogRead(MOISTURE_PIN);

    // --- EMA Filtering (smooths sensor noise) ---
    if (emaValue < 0) {
      emaValue = rawADC;  // initialize on first reading
    } else {
      emaValue = (EMA_ALPHA * rawADC) + ((1 - EMA_ALPHA) * emaValue);
    }

    // --- Normalize to 0-100% moisture ---
    // Note: higher raw ADC = drier soil in this setup, so we invert the map
    int moisturePercent = map((int)emaValue, ADC_DRY, ADC_WET, 0, 100);
    moisturePercent = constrain(moisturePercent, 0, 100);

    // --- Hysteresis (deadband) logic ---
    if (!pumpState && moisturePercent < THRESHOLD_ON) {
      pumpState = true;   // Too dry -> turn pump ON
    } else if (pumpState && moisturePercent > THRESHOLD_OFF) {
      pumpState = false;  // Wet enough -> turn pump OFF
    }
    // Between THRESHOLD_ON and THRESHOLD_OFF: hold previous state (deadband)

    digitalWrite(PUMP_PIN, pumpState ? HIGH : LOW);

    // --- Serial debug output ---
    Serial.print("Raw ADC: ");
    Serial.print(rawADC);
    Serial.print(" | EMA: ");
    Serial.print(emaValue);
    Serial.print(" | Moisture: ");
    Serial.print(moisturePercent);
    Serial.print("% | Pump: ");
    Serial.println(pumpState ? "ON" : "OFF");

    // --- LCD output ---
    lcd.setCursor(0, 0);
    lcd.print("Moisture: ");
    lcd.print(moisturePercent);
    lcd.print("%  ");  // trailing spaces clear leftover digits

    lcd.setCursor(0, 1);
    lcd.print("Pump: ");
    lcd.print(pumpState ? "ON " : "OFF");
    lcd.print("     ");  // clear leftover characters
  }
}
