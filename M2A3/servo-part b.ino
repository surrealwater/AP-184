#include <Servo.h>

Servo myServo;
int pin = A0;
int feedback = 0;
double angle_feedback = 0;
double error = 0;
double target = 0;

void setup() {
  // put your setup code here, to run once:
  myServo.attach(9);
  Serial.begin(9600);
  myServo.write(0);
}

// /360 * 270 because limit of servo is 270

void loop() {
  // put your main code here, to run repeatedly:

  float target = 90.0 / 360.0 * 270.0; //rescale because servo library assumes full 360 degrees, servo can only go until 270
  // initialize servo to 0
  myServo.write(0);
  delay(1000);

  // set it to 90
  myServo.write(target);
  delay(3000);
}
