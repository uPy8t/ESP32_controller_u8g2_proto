#include "joystick_lib.h"

// -----------CONSTRUCTOR-----------

// Constructor : Mendatory pins for X and Y axes, optional pin for button
Joystick::Joystick(byte x,byte y, int8_t buttonPin):
  m_pinX{x},
  m_pinY{y},
  m_pinButton{buttonPin}
{}


// -----------CONFIGURATION METHODS-----------

// ADC settings
void Joystick::setADCResolution(byte res){
  m_analogRes = res;
  switch(res)
  {
  case 10 : m_max_adc = 1023; break;
  case 12 : m_max_adc = 4095; break;
  }
  m_centerX = (m_max_adc+1)/2;
  m_centerY = (m_max_adc+1)/2;
  m_deadZone = (5 *((m_max_adc+1)/2)) / 100; // Update deadzone value
}

void Joystick::setADCattenuation(byte dB)
{
  switch (dB)
  {
  case 6 : m_adc_atten = ADC_6db; break;
  case 11: m_adc_atten = ADC_11db; break;
  }
}

// Axis settings
void Joystick::setInvertAxes(bool invertX, bool invertY)
{
  m_invertX = invertX;
  m_invertY = invertY;
}

void Joystick::setMapResolution(byte res){
  switch(res)
  {
  case 8 : m_max_map = 255; break;
  case 10 : m_max_map = 1023; break;
  case 12 : m_max_map = 4095; break;
  case 16 : m_max_map = 32767; break;
  default : return;
  }
  m_center_map = (m_max_map + 1) / 2;
}

// Deadzone settings
void Joystick::setDeadzone(bool enable){
  if (!enable){
    m_deadZone=0;
  }
  else {
    m_deadZone = (5 *((m_max_adc+1)/2)) / 100; 
  }
}

void Joystick::setDeadzoneSettings(dzType type, uint8_t dz)
{
  m_deadZone = (dz *((m_max_adc+1)/2)) / 100; 
  m_deadZoneType = type;
}

// Multi sampling settings
void Joystick::setMultiSample(bool enable){
  m_multiSample = enable;
}

void Joystick::setSampleCount(byte count){
  if (count == 0) count = 1;
  m_sampleCount= count;
}

// Swipe detection settings
void Joystick::setSwipeThreshold(uint16_t threshold){
  m_swipedTreshold = threshold;
}

// Debounce settings
void Joystick::setDebounce(bool enable){
  if (!enable){
    m_debounceDelay=0;
  }
  else {
    m_debounceDelay=10;
  }
}

void Joystick::setDebounceDelay(uint16_t delay){
  m_debounceDelay = delay;
}

// Auto update settings
void Joystick::setAutoUpdate (bool enable){
  m_autoUpdate = enable;
}


// -----------CALIBRATION METHOD-----------

// Center calibration
void Joystick::calibrateCenters() {

  uint32_t totalX {0};
  uint32_t totalY {0};
        
  for (byte i=0; i<10; ++i){
      if (m_invertX){totalX += (m_max_adc - analogRead(m_pinX));}
      else {totalX += analogRead(m_pinX);} 
      if (m_invertY){totalY += (m_max_adc - analogRead(m_pinY));}
      else {totalY += analogRead(m_pinY);}
  }

  m_centerX = totalX/m_sampleCount;
  m_centerY = totalY/m_sampleCount;
}


// ------------API METHODS------------

void Joystick::begin() {
  analogReadResolution(m_analogRes);
  analogSetPinAttenuation(m_pinX, m_adc_atten);
  analogSetPinAttenuation(m_pinY, m_adc_atten);
  pinMode(m_pinX, INPUT);
  pinMode(m_pinY, INPUT);
  if (m_pinButton != -1) pinMode(m_pinButton, INPUT_PULLUP);
}

// Update method
void Joystick::update (){ 

  uint16_t rawX {};
  uint16_t rawY {};

  if (m_deadZoneType == SQUARE) {
    if (m_multiSample){
        uint32_t totalX {0};
        uint32_t totalY {0};
        for (byte i=0; i<m_sampleCount; ++i){
          if (m_invertX){totalX += (m_max_adc - analogRead(m_pinX));}
          else {totalX += analogRead(m_pinX);} 
          if (m_invertY){totalY += (m_max_adc - analogRead(m_pinY));}
          else {totalY += analogRead(m_pinY);}
        }
        rawX = totalX/m_sampleCount;
        rawY = totalY/m_sampleCount;
    }
    else {
      if (m_invertX){rawX = m_max_adc - analogRead(m_pinX);}
      else {rawX = analogRead(m_pinX);}
      if (m_invertY){rawY = m_max_adc - analogRead(m_pinY);}
      else {rawY = analogRead(m_pinY);}
    }

    if (isInDeadzoneSquare (static_cast<int16_t>(rawX) - m_centerX)) rawX = m_centerX;
    if (isInDeadzoneSquare (static_cast<int16_t>(rawY) - m_centerY)) rawY = m_centerY;
  }

  if (m_deadZoneType == CIRCLE) {
    if (m_multiSample){
        uint32_t totalX {0};
        uint32_t totalY {0};
        for (byte i=0; i<m_sampleCount; ++i){
          if (m_invertX){totalX += (m_max_adc - analogRead(m_pinX));}
          else {totalX += analogRead(m_pinX);} 

          if (m_invertY){totalY += (m_max_adc - analogRead(m_pinY));}
          else {totalY += analogRead(m_pinY);} 
        }  
        rawX = totalX/m_sampleCount;
        rawY = totalY/m_sampleCount;
    }
    else {
      if (m_invertX){rawX = m_max_adc - analogRead(m_pinX);}
      else {rawX = analogRead(m_pinX);}

      if (m_invertY){rawY = m_max_adc - analogRead(m_pinY);}
      else {rawY = analogRead(m_pinY);}
    }

    if (isInDeadzoneCircle(static_cast<int16_t>(rawX)-m_centerX,static_cast<int16_t>(rawY)-m_centerY)) {
      rawX=m_centerX;
      rawY=m_centerY;
    }

    if (abs(static_cast<int16_t>(rawX)-m_centerX)<m_deadZone/2){rawX = m_centerX;}
    if (abs(static_cast<int16_t>(rawY)-m_centerY)<m_deadZone/2){rawY = m_centerY;}
}
  
  m_rawX_cache = rawX;
  m_rawY_cache = rawY;

  if (m_autoUpdate){
  m_X_used = false;
  m_Y_used = false;
  m_raw_cache_valid = true;
  }
}

// Axis read methods
uint16_t Joystick::getRawX () {

  if (m_autoUpdate){
    
    if (m_X_used){
    m_raw_cache_valid = false;
    }
  
    if (!m_raw_cache_valid){
      update();
    }

    m_X_used = true;
    updateCache();

  }

  return m_rawX_cache;
}

uint16_t Joystick::getRawY () {

  if (m_autoUpdate){

    if (m_Y_used){
    m_raw_cache_valid = false;
    }
  
    if (!m_raw_cache_valid){
      update();
    }
    m_Y_used = true;
    updateCache();
  }    
  
  return m_rawY_cache;
}

uint16_t Joystick::getX () {
  uint16_t rawX = getRawX();
  int16_t offsetX = rawX-m_centerX;
  if (offsetX>0){return map(rawX, m_centerX, m_max_adc, m_center_map, m_max_map);}
  else {return map(rawX, m_min_adc, m_centerX, m_min_map,m_center_map);};
}

u_int16_t Joystick::getY () {
  uint16_t rawY = getRawY();
  int16_t offsetY = rawY-m_centerY;
  if (offsetY>0){return map(rawY, m_centerY, m_max_adc, m_center_map, m_max_map);}
  else {return map(rawY, m_min_adc, m_centerY, m_min_map,m_center_map);};
}

uint16_t Joystick::getX (uint16_t min, uint16_t max) {
  uint16_t rawX = getRawX();
  int16_t offsetX = rawX-m_centerX;
  if (offsetX>0){return map(rawX, m_centerX, m_max_adc, (max+min)/2, max);}
  else {return map(rawX, m_min_adc, m_centerX, min,(max+min)/2);}
}

u_int16_t Joystick::getY (uint16_t min, uint16_t max) {
  uint16_t rawY = getRawY();
  int16_t offsetY = rawY-m_centerY;
  if (offsetY>0){return map(rawY, m_centerY, m_max_adc, (max+min)/2, max);}
  else {return map(rawY, m_min_adc, m_centerY, min,(max+min)/2);}
}

void Joystick::updateFromJoystick(uint16_t& x,uint16_t& y) {
  x = getX();
  y = getY();
}

float Joystick::getNormalizedX () {
  uint16_t rawX {getRawX()};
  int16_t offsetX = rawX-m_centerX;
  if (offsetX>0) return (float)(rawX-m_centerX)/(m_max_adc-m_centerX);
  return (float)(rawX-m_centerX) / (m_centerX-m_min_adc);
}

float Joystick::getNormalizedY () {
  uint16_t rawY {getRawY()};
  int16_t offsetY = rawY-m_centerY;
  if (offsetY>0) return (float)(rawY-m_centerY)/(m_max_adc-m_centerY);
  return (float)(rawY-m_centerY) / (m_centerY-m_min_adc);
}

uint16_t Joystick::getCenterX() const {
  return m_centerX;
}

uint16_t Joystick::getCenterY() const{
  return m_centerY;
}

// Rising edge detection methods
bool Joystick::movedLeft() {

  uint16_t rawX = getRawX();

  if (rawX >= m_centerX/2 && rawX < m_centerX + (m_max_adc - m_centerX)/2) {
    m_backToCenterX = true;
  }

  if (rawX < m_centerX/2 && m_backToCenterX) {
    m_backToCenterX = false;
    return true;
  }
  else {
    return false;
  }
}

bool Joystick::movedRight() {

  uint16_t rawX = getRawX() ;

  if (rawX >= m_centerX/2 && rawX < m_centerX + (m_max_adc - m_centerX)/2 && !m_backToCenterX) {
  m_backToCenterX = true;
  }
  if (rawX > (m_max_adc + m_centerX)/2 && m_backToCenterX) {
    m_backToCenterX = false;
    return true;
  }
  else {
    return false;
  }      
}

bool Joystick::movedUp() {

  uint16_t rawY = getRawY();

  if (rawY >= m_centerY/2 && rawY < m_centerY + (m_max_adc - m_centerY)/2) {
    m_backToCenterY = true;
  }

  if (rawY < m_centerY/2 && m_backToCenterY) {
    m_backToCenterY = false;
    return true;
  }
  else {
    return false;
  }
}

bool Joystick::movedDown() {

  uint16_t rawY = getRawY() ;

  if (rawY >= m_centerY/2 && rawY < m_centerY + (m_max_adc - m_centerY)/2 && !m_backToCenterY) {
  m_backToCenterY = true;
  }
  if (rawY > (m_max_adc + m_centerY)/2 && m_backToCenterY) {
    m_backToCenterY = false;
    return true;
  }
  else {
    return false;
  }      
} 

bool Joystick::swipedLeft(uint16_t threshold){
  
  uint16_t rawX = getRawX();

  if (rawX < m_centerX/2 && (millis() - m_startTime > threshold)) {
    m_startTime = millis();
    return true;
  }
  else {
    return false;
  }
}

bool Joystick::swipedRight(uint16_t threshold){
  
  uint16_t rawX = getRawX();

  if (rawX > (m_max_adc + m_centerX)/2 && (millis() - m_startTime > threshold)) {
    m_startTime = millis();
    return true;
  }
  else {
    return false;
  }
}

bool Joystick::swipedUp(uint16_t threshold){
  
  uint16_t rawY = getRawY();

  if (rawY < m_centerY/2 && (millis() - m_startTime > threshold)) {
    m_startTime = millis();
    return true;
  }
  else {
    return false;
  }
}

bool Joystick::swipedDown(uint16_t threshold){
  
  uint16_t rawY = getRawY();

  if (rawY > (m_max_adc + m_centerY)/2 && (millis() - m_startTime > threshold)) {
    m_startTime = millis();
    return true;
  }
  else {
    return false;
  }
}

bool Joystick::swipedLeft(){
  return swipedLeft(m_swipedTreshold);
}

bool Joystick::swipedRight(){
  return swipedRight(m_swipedTreshold);
}

bool Joystick::swipedUp(){
  return swipedUp(m_swipedTreshold);
}

bool Joystick::swipedDown(){
  return swipedDown(m_swipedTreshold);
}


// Button methods
void Joystick::buttonUpdate() {
  if (m_pinButton == -1) return;
  if (m_debounceDelay == 0) {
    m_buttonCurrentState = !digitalRead(m_pinButton);
    return;
  }
  bool reading = !digitalRead(m_pinButton);
  if (reading != m_buttonPrevReading) {
    m_lastDebounceTime = millis();
  }
  if ((millis() - m_lastDebounceTime) > m_debounceDelay) {
    m_buttonCurrentState = reading;
  }
  m_buttonPrevReading = reading;
} 

bool Joystick::isPressed () {
  buttonUpdate();
  return m_buttonCurrentState;
}

bool Joystick::clicked () {
  buttonUpdate();
  bool risingEdge = m_buttonCurrentState && (m_buttonCurrentState!=m_buttonClickedFlag);
  m_buttonClickedFlag=m_buttonCurrentState; 
  return risingEdge;
} 

bool Joystick::released () {
  buttonUpdate();
  bool fallingEdge = !m_buttonCurrentState && (m_buttonCurrentState!=m_buttonReleasedFlag);
  m_buttonReleasedFlag=m_buttonCurrentState;
  return fallingEdge;
}


// -----------PRIVATE METHODS-----------

// Deadzone check methods
bool Joystick::isInDeadzoneCircle(int16_t offX, int16_t offY) const {
  
  int32_t sq = offX*offX+offY*offY;
  int32_t dzsq = m_deadZone*m_deadZone;
  return (sq<dzsq);
}

bool Joystick::isInDeadzoneSquare(int16_t offset) const {
  return (abs(offset)<m_deadZone);
}

// Cache update method
void Joystick::updateCache() {
  if (m_X_used && m_Y_used)
  {
    m_X_used = false;
    m_Y_used = false;
    m_raw_cache_valid = false;
  }
}
