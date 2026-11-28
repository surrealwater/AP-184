const int pwmPin = 3; 
const int sensorPin = A0;

void setup() {
  // Starts a continuous 1000 Hz, 50% duty cycle signal on pwmPin
  Serial.begin(115200);  // High baud rate prevents Serial from slowing down sampling
  tone(pwmPin, 1000); // Using tone to provide the pwm signal so that it doesn't have to be in the loop
}

void loop() {
  int value = analogRead(sensorPin);
  Serial.println(value);
}