// MQ-135 Gas Sensor with CO2 Estimation + LED Indicators

const int mq135Pin = A0;        // Analog pin connected to MQ-135 AOUT
const float R0 = 489.3;         // Calibrated R0 in clean air (in kΩ)
const float RL = 10.0;          // Load resistor value in kΩ

const int redLed = 2;           // Red LED pin
const int greenLed = 3;         // Green LED pin

const float CO2_THRESHOLD = 150.0; // CO2 ppm threshold (adjust as needed)

void setup() {
  Serial.begin(9600);
  Serial.println("MQ-135 CO2 Estimation with LED Indicators");

  pinMode(redLed, OUTPUT);
  pinMode(greenLed, OUTPUT);
}

void loop() {
  int adcValue = analogRead(mq135Pin);
  float voltage = adcValue * (5.0 / 1023.0); // Convert ADC to voltage

  float Rs = ((5.0 - voltage) / voltage) * RL;
  float ratio = Rs / R0;

  // CO2 ppm estimation (approximate formula from MQ-135 datasheet)
  float ppm = 116.6020682 * pow(ratio, -2.769034857);

  // Serial Output
  Serial.print("ADC: ");
  Serial.print(adcValue);
  Serial.print(" | Voltage: ");
  Serial.print(voltage, 3);
  Serial.print(" V | Rs: ");
  Serial.print(Rs, 2);
  Serial.print(" kΩ | Ratio: ");
  Serial.print(ratio, 3);
  Serial.print(" | CO₂: ");
  Serial.print(ppm, 2);
  Serial.println(" ppm");

  // LED Indicator Logic
  if (ppm >= CO2_THRESHOLD) {
    digitalWrite(redLed, HIGH);
    digitalWrite(greenLed, LOW);
  } else {
    digitalWrite(redLed, LOW);
    digitalWrite(greenLed, HIGH);
  }

  delay(2000); // Delay 2 seconds
}