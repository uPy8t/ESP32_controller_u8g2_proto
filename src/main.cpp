#include "u8g2Menu.h"
#include "joystickCode.h"
#include "buttonCode.h"
#include "bluetoothCode.h"
#include "macrosPin.h"


bluetoothConfig currentBluetoothConfig = PLAYSTATION;

void setup() {
    Serial.begin(115200);
    Wire.begin(PIN_SDA,PIN_SCK); Wire.setClock(400000);

    u8g2.begin();
    u8g2.clearBuffer();
    u8g2.setFont(u8g2_font_ncenB08_tr);
    u8g2.sendBuffer();

    setupButtons();
    setupJoysticks();
    bluetoothSetup();
}

void loop () {

    bluetoothLoop();

    if (Menu.screenType == SCREEN_VIEWER) {
        if (activeViewer != nullptr) activeViewer();
        joyL.update();
        joyR.update();
        if (joyL.clicked()) Menu.back();
        if (joyR.clicked()) Menu.home();
    }
    else {
        Menu.draw();
        joyL.update();
        joyR.update();

        if (joyL.swipedDown(300)) Menu.down();
        if (joyL.swipedUp(300)) Menu.up();
        if (joyL.clicked()) Menu.back();
        if (joyR.clicked()) Menu.select();
    }

}