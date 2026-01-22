#ifndef JOYSTICKCODE_H
#define JOYSTICKCODE_H

#include <joystick_lib.h>

extern Joystick joyL; // Left joystick on pins 35 (X), 34 (Y) and 27 (button)
extern Joystick joyR; // Right joystick on pins 39 (X), 36 (Y) and 26 (button)

void setupJoysticks();

#endif