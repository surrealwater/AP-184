#include <Servo.h>

Servo myServo;
int pin = A0;
int val = 0;

void setup() {
  // put your setup code here, to run once:
  myServo.attach(9);
  Serial.begin(9600);
}

// /360 * 270 because limit of servo is 270

void loop() {
  // testing the servo, going from 0 to 180 degrees at 10 degree increments
  for (float i = 0; i<=180; i += 10){
    myServo.write(i / 360 * 270);
    delay(1000);
    val = analogRead(pin);
    Serial.println(i);
    Serial.println(val);
    delay(2000);
  }
}
