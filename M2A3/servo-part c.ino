#include <Servo.h>

Servo myServo;
int pin = A0;
int feedback = 0;
double angleFeedback = 0;
double error = 0;
double target = 90 * 270 / 360;
double integral = 0;
unsigned long Time = 0;
unsigned long timePrev = 0;
unsigned long elapsedTime = 0;
double previousError = 0;
double pTerm = 0;
double iTerm = 0;
double dTerm = 0;
double adjustment = 0;
double currentServoPos = 0;



//float Kp = 0.000001; //1.3 best 1.6? 1.46 best, test lower: 1.458, test higher:
// best so far is 1.458
//float Kd = 0.1;
//float Ki = 0.0;

// final results
// Constants //
//float Kp = 0.0000000000000000001;  //1.3 best 1.6? 1.46 best, test lower: 1.458, test higher:
// best so far is 1.458
//float Kd = 0.01;
//float Ki = 0.0;

// Constants //
float Kp = 0;
float Kd = 0;
float Ki = 0;

void setup() {
  myServo.attach(9);
  Serial.begin(9600);
  myServo.write(0);
  delay(1000);
  timePrev = millis();
}
void loop() {
  Time = millis();
  elapsedTime = Time - timePrev;
  // Only run PID calculation once at least 0.1 milliseconds have passed
  if (elapsedTime >= 0.1) {
    timePrev = Time;
    feedback = analogRead(pin);
    angleFeedback = (0.4636 * feedback) - 20.19;
    // Calculate Error
    error = target - angleFeedback;
    // Integral Term
    integral += error;
    integral = constrain(integral, -5, 5);
    // Derivative Term
    double derivative = (error - previousError) / elapsedTime;
    previousError = error;
    // Weighted Components
    pTerm = Kp * error;
    iTerm = Ki * integral;
    dTerm = Kd * derivative;
    // Summing Block
    adjustment = pTerm + iTerm + dTerm;
    // Processing Block
    currentServoPos = target + adjustment;
    currentServoPos = constrain(currentServoPos, 0, 180);
    myServo.write(round(currentServoPos));
  }
}


