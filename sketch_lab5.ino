// --- Constants (Hardware Pins & Scaling Bounds) ---
const uint8_t POT_PIN    = 34;  // Analog input (potentiometer)
const uint8_t BUTTON_PIN = 18;  // Digital input (active-LOW push button)
const uint8_t LED1_PIN   = 19;  // PWM output 1
const uint8_t LED2_PIN   = 23;  // PWM output 2

const int ADC_MIN  = 0;
const int ADC_MAX  = 4095;
const int DUTY_MIN = 0;
const int DUTY_MAX = 255;

// --- State & Reading Variables ---
bool isEnabled   = false;
int rawKnob      = 0;
int targetDuty   = 0;

// --- Processing Helper ---
int scaleToDuty(int raw) {
  int clamped = constrain(raw, ADC_MIN, ADC_MAX);
  return map(clamped, ADC_MIN, ADC_MAX, DUTY_MIN, DUTY_MAX);
}

// --- 1. Input Stage ---
void readInputs() {
  // INPUT_PULLUP reads LOW when pressed and HIGH when released
  isEnabled = (digitalRead(BUTTON_PIN) == LOW);
  rawKnob   = analogRead(POT_PIN);
}

// --- 2. Processing Stage ---
void processControl() {
  if (isEnabled) {
    targetDuty = scaleToDuty(rawKnob);
  } else {
    targetDuty = DUTY_MIN;
  }
}

// --- 3. Output Stage ---
void applyOutputs() {
  analogWrite(LED1_PIN, targetDuty);
  analogWrite(LED2_PIN, targetDuty);

  Serial.print("Button: ");
  Serial.print(isEnabled ? "HELD (ENABLED)" : "RELEASED (DISABLED)");
  Serial.print(" | Raw ADC: ");
  Serial.print(rawKnob);
  Serial.print(" | PWM Duty: ");
  Serial.println(targetDuty);
}

void setup() {
  Serial.begin(115200);
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  pinMode(LED1_PIN, OUTPUT);
  pinMode(LED2_PIN, OUTPUT);


  analogWrite(LED1_PIN, DUTY_MIN);
  analogWrite(LED2_PIN, DUTY_MIN);
}

void loop() {
  readInputs();
  processControl();
  applyOutputs();
  delay(200);
}
