#ifndef BUTTONCODE_H
#define BUTTONCODE_H

#include <Adafruit_MCP23X17.h>
#include <vector>
#include "ButtonMCP_lib.h"

extern std::vector<ButtonMCP> Buttons;
void setupButtons();

#endif