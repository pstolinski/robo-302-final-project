#include <Arduino.h>
#include "stepper.h"
#include "solenoid.h"
// The linear actuator (Pull It) is broken, so this program does not use it.
// linearActuator.h/.cpp are kept in case it gets replaced.

// The three moves the robot can make
#define BOP   1
#define PULL  2
#define TWIST 3

// The game: a guess for now. Change it once we record a real game.
// The game starts with a PULL.
int sequence[] = {
  PULL,
  BOP, TWIST, PULL, BOP, BOP,
  TWIST, PULL, TWIST, BOP, PULL,
  BOP, TWIST, TWIST, PULL, BOP
};

// How many moves are in the list above (counted for us)
int numMoves = sizeof(sequence) / sizeof(sequence[0]);

// Timing in milliseconds (guesses, tune these on the real toy)
#define START_WAIT  1500   // wait between the first moves
#define SPEED_UP      50   // the wait gets this much shorter after each move
#define MIN_WAIT     600   // the wait never gets shorter than this

// Move settings (guesses, tune these on the real toy)
#define BOP_TIME     150   // how long the solenoid stays on (ms)
#define TWIST_STEPS   50   // how far the stepper turns for one twist

// Start button: the BOOT button on the ESP32-S2 board
#define START_BUTTON 0

void bop() {
  solenoidOn();
  delay(BOP_TIME);
  solenoidOff();
}

void pull() {
  // The actuator is broken, so the robot skips Pull It and just waits.
  Serial.println("  (Pull It skipped: actuator out of service)");
}

void twist() {
  stepperCW(TWIST_STEPS);   // twist
  stepperCCW(TWIST_STEPS);  // twist back
}

void playGame() {
  int waitTime = START_WAIT;

  for (int i = 0; i < numMoves; i++) {
    if (sequence[i] == BOP) {
      Serial.println("BOP");
      bop();
    } else if (sequence[i] == PULL) {
      Serial.println("PULL");
      pull();
    } else if (sequence[i] == TWIST) {
      Serial.println("TWIST");
      twist();
    }

    // Wait for the next command, then speed up a little
    delay(waitTime);
    waitTime = waitTime - SPEED_UP;
    if (waitTime < MIN_WAIT) {
      waitTime = MIN_WAIT;
    }
  }

  Serial.println("Game over");
}

void setup() {
  Serial.begin(115200);
  stepperInit();
  solenoidInit();
  pinMode(START_BUTTON, INPUT_PULLUP);

  Serial.println("Ready. Press BOOT to play.");
  Serial.println("Or type in the serial monitor: b = bop, t = twist, g = play game");
}

void loop() {
  // The button reads LOW when it is pressed
  if (digitalRead(START_BUTTON) == LOW) {
    playGame();
  }

  // Test one move at a time from the serial monitor
  if (Serial.available() > 0) {
    char c = Serial.read();
    if (c == 'b') {
      Serial.println("BOP");
      bop();
    } else if (c == 't') {
      Serial.println("TWIST");
      twist();
    } else if (c == 'g') {
      playGame();
    }
  }
}
