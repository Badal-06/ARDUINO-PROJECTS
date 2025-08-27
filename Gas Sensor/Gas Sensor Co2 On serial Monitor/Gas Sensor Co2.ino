const int mq135Pin = A0;  // Analog pin connected to AOUT
const float RL = 10.0;    // Load resistance in kilo-ohms (typically 10K)

void setup() {
  Serial.begin(9600);
}

void loop() {
  int adcValue = analogRead(mq135Pin);
  float voltage = adcValue * (5.0 / 1023.0);
  
  // Rs = (5V - Vout) / Vout * RL
  float Rs = ((5.0 - voltage) / voltage) * RL;

  Serial.print("ADC: ");
  Serial.print(adcValue);
  Serial.print(" | Voltage: ");
  Serial.print(voltage, 3);
  Serial.print(" V | Rs: ");
  Serial.print(Rs, 2);
  Serial.println(" kΩ");

  delay(1500); // Wait 2 seconds before next reading
}