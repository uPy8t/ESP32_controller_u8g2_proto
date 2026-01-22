#ifndef BUTTON_MCP_LIB_H
#define BUTTON_MCP_LIB_H
#include <Arduino.h>
#include <Adafruit_MCP23X17.h>

class ButtonMCP {

    public:
    
    ButtonMCP(byte pin, Adafruit_MCP23X17 &mcp);

    // Debounce settings
    void setDebounce(bool enable);

    void setup();

    void setDebounceDelay(uint16_t delay);

    bool isPressed ();

    bool clicked (); 

    bool released ();

    private:

    byte m_MCP_button_pin {};
    Adafruit_MCP23X17 m_MCP {};

    // Button parameters
    bool m_buttonCurrentState {false}; // Current reading of the button
    bool m_buttonPrevReading {false}; // Previous reading of the button
    bool m_buttonClickedFlag {false}; // Flag to indicate a click event
    bool m_buttonReleasedFlag {false}; // Flag to indicate a release event
    // Debounce parameters
    uint16_t m_debounceDelay {10}; // Debounce delay in ms || Default : 10 ms
    uint32_t m_lastDebounceTime {0}; // Last time the button state changed (in ms)

    void buttonUpdate();

};

#endif

