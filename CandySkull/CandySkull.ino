#include <Servo.h>

Servo jawServo;
Servo candyLidServo;

#define jawServoPin 8
#define candyLidServoPin 9

const int joystickPin = A0;     // Joystick up/down
const int deadzone = 20;        // Ignore small joystick movements near center
const float speed = 0.6;        // Adjust for faster/slower movement (0.1-2.0)

//jaw closed: 70
//candy open: 10
//candy closed: 135
int startingJawPosition = 70;
int startingCandyPosition = 140;

int openCandyPosition = 5;
int jawOpen = 130;


int lastButtonState = LOW;
bool lidOpen = false;

void setup() {
  jawServo.attach(jawServoPin);
  candyLidServo.attach(candyLidServoPin);
  
  pinMode(6, INPUT_PULLUP); // Use Arduino's internal pull-up

  candyLidServo.write(startingCandyPosition); // closed
  jawServo.write(startingJawPosition);

}

void loop() {
  int buttonState = digitalRead(6);

  if (buttonState == LOW && lastButtonState == HIGH) {
    lidOpen = !lidOpen; // toggle state
    if (lidOpen) {
      candyLidServo.write(openCandyPosition); // open to 90°
    } else {
      candyLidServo.write(startingCandyPosition); // closed
    }
    delay(300); // debounce delay
  }
  lastButtonState = buttonState;

   int joystickVal = analogRead(joystickPin);
  
  // Calculate offset from center (512 is middle)
  int offset = joystickVal - 512;
  
  // Apply deadzone - ignore small movements near center
  if (abs(offset) < deadzone) {
    offset = 0;
  }
  
  // Adjust current angle based on joystick position
  startingJawPosition += offset * speed * 0.01;
  
  // Keep within limits
  startingJawPosition = constrain(startingJawPosition, startingJawPosition, jawOpen);
  
  // Move servo
  jawServo.write(startingJawPosition);
  
  delay(20);  // Smooth update rate
}
