
#include "ButtonMCP_lib.h"

ButtonMCP::ButtonMCP(byte pin, Adafruit_MCP23X17 &mcp):
    m_MCP_button_pin {pin},
    m_MCP {mcp}
{}

void ButtonMCP::setup() {
    m_MCP.pinMode(m_MCP_button_pin,INPUT_PULLUP);
}

void ButtonMCP::setDebounce(bool enable){
    if (!enable){
        m_debounceDelay=0;
    }
    else {
        m_debounceDelay=10;
    }

}

void ButtonMCP::setDebounceDelay(uint16_t delay){
    m_debounceDelay = delay;
}


bool ButtonMCP::isPressed () {
    buttonUpdate();
    return m_buttonCurrentState;
}

 bool ButtonMCP::clicked () {
    buttonUpdate();
    bool risingEdge = m_buttonCurrentState && (m_buttonCurrentState!=m_buttonClickedFlag);
    m_buttonClickedFlag=m_buttonCurrentState; 
    return risingEdge;
} 

bool ButtonMCP::released () {
    buttonUpdate();
    bool fallingEdge = !m_buttonCurrentState && (m_buttonCurrentState!=m_buttonReleasedFlag);
    m_buttonReleasedFlag=m_buttonCurrentState;
    return fallingEdge;
}

void ButtonMCP::buttonUpdate() {
    if (m_debounceDelay == 0) {
        m_buttonCurrentState = !m_MCP.digitalRead(m_MCP_button_pin);
        return;
    }
    bool reading = !m_MCP.digitalRead(m_MCP_button_pin);
    if (reading != m_buttonPrevReading) {
        m_lastDebounceTime = millis();
    }
    if ((millis() - m_lastDebounceTime) > m_debounceDelay) {
        m_buttonCurrentState = reading;
    }
    m_buttonPrevReading = reading;
} 