/*
 * A simple sketch to control a pan-tilt mechanism for DC fan with potentiometers
 * Three potentiometers are included to control the Fan speed, Pan and Tilt actions respectively
 * Written by Engr. Dean Etim on 22-Nov-2024
*/

// Start with including the Library
#include <Servo.h>

// Setup your servo motors as objects
Servo panServo;
Servo tiltServo;

// Declare the pins where the servos are connected
int panServoPin = 5;
int tiltServoPin = 6;

// Declare the pins where the buttons are connected
int panControl = A0;
int tiltControl = A2;
int speedControl = A4;

// Dc motor
int forwardPin = 9;
int reversePin = 10;
int speedPin = 11;

void setup() {
  // Attach your servos
  panServo.attach(panServoPin);
  tiltServo.attach(tiltServoPin);

  // Initialize the serial monitor
  Serial.begin(9600);

  // Setup motor control pins
  pinMode(forwardPin, OUTPUT);
  pinMode(reversePin, OUTPUT);
  pinMode(speedPin, OUTPUT);
  pinMode(tiltServoPin, OUTPUT);
  pinMode(panServoPin, OUTPUT);

  // set Defualt direction of rotation to CLOCKWISE
  digitalWrite(forwardPin, 0);
  digitalWrite(reversePin, 1);

}  // end setup

void loop() {
  // fetch reading from the potentiometer
  int pan = map(analogRead(panControl), 0, 1023, 0, 180);
  int tilt = map(analogRead(tiltControl), 0, 1023, 50, 180);
  int fanSpeed = map(analogRead(speedControl), 0, 1023, 0, 150);

  // control tilt-servo and pan-servo
  panServo.write(pan);
  tiltServo.write(tilt);
  delay(10);

  // control DC motor
  analogWrite(speedPin, fanSpeed);
  delay(10);

  // // Feedback on the serial monitor
  Serial.print("Pan position: ");
  Serial.println(pan);
  Serial.print("Tilt position: ");
  Serial.println(tilt);
  Serial.print("Motor Speed: ");
  Serial.println(fanSpeed);
  Serial.println();

  delay(10);

}  // end main-loop
