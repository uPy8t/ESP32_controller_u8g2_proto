#ifndef BLUETOOTHCODE_H
#define BLUETOOTHCODE_H

#include <BLEGamepad.h>

extern BleGamepad bleGamepad;

enum bluetoothConfig
{
    PLAYSTATION,
    ANDROID,
    WINDOWS
};

extern bluetoothConfig currentBluetoothConfig;


void setBLConfig(bluetoothConfig config);

void checkBLConfig();

void bluetoothSetup();

void bluetoothLoop();





#endif