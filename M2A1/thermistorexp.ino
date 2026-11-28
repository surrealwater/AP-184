#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// lcd
LiquidCrystal_I2C lcd(0x27, 16, 2); 

// other variables
int sensorPin = A0;
int sensorValue = 0;
float maxVoltage = 5.0;
float R23 = 1000.0;

void setup(){
  Serial.begin(9600);

  // initializing the lcd on setup
  lcd.init();
  lcd.backlight();

  lcd.setCursor(0,0);
  lcd.print("Resistance(Ohms)");
}

void loop(){
  // reading the sensor value from the analog in pin A0
  sensorValue = analogRead(sensorPin);
  // rescaling the ADC values to voltage (adc from 0 to 1023; voltage from 0V to 5V)
  float voltage = sensorValue * (maxVoltage / 1023.0);
  // voltage divider rewritten to get the resistance of the thermistor
  float resistance = R23 * (maxVoltage - voltage) / voltage;
  // print it on the lcd
  Serial.println(resistance);
  lcd.setCursor(0,1);
  lcd.print(resistance);
  delay(100);
}