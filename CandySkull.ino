#include <Servo.h>

Servo jawServo;
Servo candyLidServo;

#define jawServoPin 8
#define candyLidServoPin 9

//jaw closed: 70
//candy open: 10
//candy closed: 135
int startingJawPosition = 70;
int startingCandyPosition = 130;

int openCandyPosition = 10;


int lastButtonState = LOW;
bool lidOpen = false;

void setup() {
  jawServo.attach(jawServoPin);
  candyLidServo.attach(candyLidServoPin);
  
  pinMode(6, INPUT_PULLUP); // Use Arduino's internal pull-up

  candyLidServo.write(startingCandyPosition); // closed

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
}
