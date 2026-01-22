# include "joystickCode.h"
# include "macrosPin.h"

Joystick joyL {PIN_JOYSTICK_LEFT_X,PIN_JOYSTICK_LEFT_Y,PIN_JOYSTICK_LEFT_BTN}; 
Joystick joyR {PIN_JOYSTICK_RIGHT_X,PIN_JOYSTICK_RIGHT_Y,PIN_JOYSTICK_RIGHT_BTN};


void setupJoysticks() {
    joyL.setInvertAxes(true, true);
    joyL.setDeadzoneSettings(CIRCLE,5);
    joyL.setSampleCount(10);
    joyL.setADCattenuation(6);
    joyL.setAutoUpdate(false);
    joyL.begin();
    joyL.calibrateCenters();

    joyR.setDeadzoneSettings(CIRCLE,5);
    joyR.setSampleCount(10);
    joyR.setADCattenuation(6);
    joyR.setAutoUpdate(false);
    joyR.begin();
    joyR.calibrateCenters();
}