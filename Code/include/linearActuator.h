#ifndef LINEARACTUATOR_H
#define LINEARACTUATOR_H

#include <Arduino.h>

#define SDA_PIN 8
#define SCL_PIN 9
#define JRK_ADDRESS 11

// The two ends of the actuator. Don't use these in the game:
// there are no limit switches, so hitting the ends can break it.
#define RETRACT_TARGET 200
#define EXTEND_TARGET 3200

// Pull It positions. Not checked yet: test them in the Jrk utility first.
#define PULL_REST_TARGET 2350    // handle at rest
#define PULL_PULLED_TARGET 1050  // handle pulled out

#define POSITION_TOLERANCE 40
#define MOVE_TIMEOUT 5000

void linearActuatorInit();
void linearActuator(int target);

#endif
