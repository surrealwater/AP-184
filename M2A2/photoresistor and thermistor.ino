int ledPin = 12;
int sensorPinX = A0;
int sensorPinY = A1;
int sensorValueX = 0;
int sensorValueY = 0;
float maxVoltage = 5.0;
float R23 = 1000.0;

void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);
}

void loop() {
  // for the photoresistor, just use sensorPinX
  // for the joystick, use both sensorPinX and sensorPinY for the left-right and up-down pairs
  // however, do print the sensorPinX and sensorPinY separately since printing both slows down the sampling rate somehow
  sensorValueX = analogRead(sensorPinX);
  sensorValueY = analogRead(sensorPinY);
  Serial.println(sensorValueX);
}

void loop() {
  // get the value from the sensorPinX (or sensorPinY)
  value = analogRead(sensorPinX);
  // rescale ADC to voltage
  voltage = value * maxVoltage / 1023.0;
  // print on serial monitor
  Serial.println(voltage);
}