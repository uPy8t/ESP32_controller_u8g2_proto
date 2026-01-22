#include "bluetoothCode.h"
#include "macrosPin.h"
#include "buttonCode.h"
#include "joystickCode.h"

constexpr uint8_t numOfButtons = 11;
constexpr uint8_t numOfHats = 1; 

byte idCross;
byte idCircle;
byte idSquare;
byte idTriangle;
byte idL1;
byte idR1;
byte idL2;
byte idR2;
byte idDown;
byte idUp;
byte idLeft;
byte idRight;
byte idSelect;
byte idStart;
byte idHome;

void setBLConfig(bluetoothConfig config) {
    currentBluetoothConfig = config;
}

BleGamepad bleGamepad("ESP32 Controller","uPi8_t",100);

BleGamepadConfiguration bleGamepadConfig;

void bluetoothSetup() {
    setBLConfig(PLAYSTATION);
    checkBLConfig();
    bleGamepadConfig.setButtonCount(numOfButtons);
    bleGamepadConfig.setHatSwitchCount(numOfHats);
    bleGamepad.begin(&bleGamepadConfig);
}

void checkBLConfig() {
    if (currentBluetoothConfig == PLAYSTATION) {
        idCross = BUTTON_1;
        idCircle = BUTTON_2;   
        idSquare = BUTTON_3;
        idTriangle = BUTTON_4;
        idL1 = BUTTON_5;
        idR1 = BUTTON_6;
        idL2 = BUTTON_7;
        idR2 = BUTTON_8;
        idSelect = BUTTON_9;
        idStart = BUTTON_10;
        idHome = BUTTON_11;
    }
    else if (currentBluetoothConfig == ANDROID) {
        idCross = BUTTON_1;
        idCircle = BUTTON_2;   
        idSquare = BUTTON_3;
        idTriangle = BUTTON_4;
        idL1 = BUTTON_5;
        idR1 = BUTTON_6;
        idL2 = BUTTON_7;
        idR2 = BUTTON_8;
        idSelect = BUTTON_9;
        idStart = BUTTON_10;
        idHome = BUTTON_11;
    }
    else if (currentBluetoothConfig == WINDOWS) {
        idCross = BUTTON_1;
        idCircle = BUTTON_2;   
        idSquare = BUTTON_3;
        idTriangle = BUTTON_4;
        idL1 = BUTTON_5;
        idR1 = BUTTON_6;
        idL2 = BUTTON_7;
        idR2 = BUTTON_8;
        idSelect = BUTTON_9;
        idStart = BUTTON_10;
        idHome = BUTTON_11;
    }
}

void bluetoothLoop() {
    if(bleGamepad.isConnected()) {
        if (Buttons[PIN_MCP_BUTTON_CROSS].clicked()) bleGamepad.press(idCross);
        if (Buttons[PIN_MCP_BUTTON_CROSS].released()) bleGamepad.release(idCross);

        if (Buttons[PIN_MCP_BUTTON_CIRCLE].clicked()) bleGamepad.press(idCircle);
        if (Buttons[PIN_MCP_BUTTON_CIRCLE].released()) bleGamepad.release(idCircle);

        if (Buttons[PIN_MCP_BUTTON_SQUARE].clicked()) bleGamepad.press(idSquare);
        if (Buttons[PIN_MCP_BUTTON_SQUARE].released()) bleGamepad.release(idSquare);

        if (Buttons[PIN_MCP_BUTTON_TRIANGLE].clicked()) bleGamepad.press(idTriangle);
        if (Buttons[PIN_MCP_BUTTON_TRIANGLE].released()) bleGamepad.release(idTriangle);

        if (Buttons[PIN_MCP_BUTTON_L1].clicked()) bleGamepad.press(idL1);
        if (Buttons[PIN_MCP_BUTTON_L1].released()) bleGamepad.release(idL1);

        if (Buttons[PIN_MCP_BUTTON_R1].clicked()) bleGamepad.press(idR1);
        if (Buttons[PIN_MCP_BUTTON_R1].released()) bleGamepad.release(idR1);

        if (Buttons[PIN_MCP_BUTTON_L2].clicked()) bleGamepad.press(idL2);
        if (Buttons[PIN_MCP_BUTTON_L2].released()) bleGamepad.release(idL2);

        if (Buttons[PIN_MCP_BUTTON_R2].clicked()) bleGamepad.press(idR2);
        if (Buttons[PIN_MCP_BUTTON_R2].released()) bleGamepad.release(idR2);

        if (Buttons[PIN_MCP_BUTTON_SELECT].clicked()) bleGamepad.press(idSelect);
        if (Buttons[PIN_MCP_BUTTON_SELECT].released()) bleGamepad.release(idSelect);

        if (Buttons[PIN_MCP_BUTTON_START].clicked()) bleGamepad.press(idStart);
        if (Buttons[PIN_MCP_BUTTON_START].released()) bleGamepad.release(idStart);

        if (Buttons[PIN_MCP_BUTTON_HOME].clicked()) bleGamepad.press(idHome);
        if (Buttons[PIN_MCP_BUTTON_HOME].released()) bleGamepad.release(idHome);

        joyL.update();
        joyR.update();

        bleGamepad.setX(joyL.getX());
        bleGamepad.setY(joyL.getY());
        bleGamepad.setZ(joyR.getX());
        bleGamepad.setRZ(joyR.getY());

        bleGamepad.sendReport();
    }
}