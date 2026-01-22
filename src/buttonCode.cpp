#include "buttonCode.h"
#include "macrosPin.h"

Adafruit_MCP23X17 mcp;
std::vector<ButtonMCP> Buttons {};

void setupButtons() {

  if (!mcp.begin_I2C()) {
    Serial.println("Error.");
    while (1);
  }

  for (byte i {0}; i<16;++i){
    ButtonMCP button (i,mcp);
    Buttons.push_back(button);
    Buttons[i].setup();
  }
}
