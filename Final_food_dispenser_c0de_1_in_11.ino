#include <Servo.h>

Servo dispenserServo;

// Pins
const int buttonPin = 10;
const int greenLED = 3;
const int redLED = 4;
const int servoPin = 7;

bool lastButtonState = HIGH;

// Counts button presses
int pressCount = 0;

void setup() {

  pinMode(buttonPin, INPUT_PULLUP);

  pinMode(greenLED, OUTPUT);
  pinMode(redLED, OUTPUT);

  dispenserServo.attach(servoPin);
  Serial.begin (9600);

  // Starting position
  dispenserServo.write(180);
}

void loop() {

  bool buttonState = digitalRead(buttonPin);
Serial.println (buttonState);
  // Detect button press
  if (buttonState == LOW && lastButtonState == HIGH) {

    delay(50); // debounce

    if (digitalRead(buttonPin) == LOW) {

      pressCount++;

      digitalWrite(greenLED, LOW);
      digitalWrite(redLED, LOW);

      // Every 11th press
      if (pressCount >= 11) {

        digitalWrite(redLED, HIGH);

        delay(1000);

        digitalWrite(redLED, LOW);

        // Reset counter
        pressCount = 0;
      }
      else {

        // Normal dispense
        digitalWrite(greenLED, HIGH);

        dispenserServo.write(90);
        delay(450);

        dispenserServo.write(180);
        delay(500);

        digitalWrite(greenLED, LOW);
      }
    }
  }

  lastButtonState = buttonState;
}