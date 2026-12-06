#include <ESP32Servo.h>

Servo myServo;

int servoPin = 18;
void setup() {
   // put your setup code here, to run once:

   myServo.attach(servoPin);
   Serial.begin (115200);
}
void loop() {
  if(Serial.available()){
   int angle = Serial.parseInt();
   myServo.write(angle);
  }
  delay(20);
}
