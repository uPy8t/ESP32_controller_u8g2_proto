#ifndef JOYSTICK_LIB_H
#define JOYSTICK_LIB_H
#include <cstdint> // for uint8_t, uint16_t, int16_t
#include <Arduino.h> // for byte, analogRead, pinMode, digitalRead, HIGH, LOW, map, sqrt, abs

// Enum
enum dzType {CIRCLE, SQUARE};

class Joystick {
  
  //-----------PUBLIC INTERFACE-----------

  public:
  // -----------CONSTRUCTOR-----------
  Joystick(byte, byte,int8_t=-1);   // X pin, Y pin, optional button pin

  // -----------CONFIGURATION METHODS-----------

  // ADC settings
  void setADCResolution(byte);      // in bits : 10 or 12 || Default : 12
  void setADCattenuation(byte);     // in db : 6 or 11 || Default : 11
  //Mapping settings
  void setMapResolution(byte);      // in bits : 8,10,12 or 16 || Default : 16
  // Deadzone settings
  void setDeadzone(bool);           // Enable/Disable deadzone || Default : enabled
  void setDeadzoneSettings(dzType, uint8_t);     // Set deadzone type : CIRCLE or SQUARE || Default : CIRCLE , Set deadzone value in % of half scale (0-100) || Default : 5%
  // Axis settings
  void setInvertAxes(bool,bool);    // Invert X and/or Y axes || Default : false,false
  void calibrateCenters();                // Read current position as center
  // Multi sampling settings
  void setMultiSample(bool);        // Enable/Disable multi sampling (averaging 4 samples) || Default : enabled 
  void setSampleCount(byte);        // Set number of samples for multi sampling || Default : 4
  // Button settings
  void setDebounce(bool);           // Enable/Disable button debounce || Default : enabled
  void setDebounceDelay(uint16_t);  // Set debounce delay in ms || Default : 10 ms
  // Auto update settings
  void setAutoUpdate (bool enable);    // Enable/Disable automatic update of raw values when calling getRawX/getRawY || Default : enabled

  // ------------METHODS------------

  // Setup method
  void begin(); // Initialize pins and ADC settings, to be called in setup()

  // Update method
  void update (); // Read raw values from ADC pins, apply inversion, deadzone and multi sampling

  // Axis methods
  uint16_t getRawX();         // Value from ADC PIN reading
  uint16_t getRawY();
  uint16_t getX();            // Value mapped to the set resolution
  uint16_t getY();
  uint16_t getX(uint16_t min, uint16_t max); // Value mapped to a custom range
  uint16_t getY(uint16_t min, uint16_t max);
  float getNormalizedX();     // Value Normalized between -1.0 and 1.0
  float getNormalizedY();
  void updateFromJoystick(uint16_t&,uint16_t&); // Update two variables with mapped X and Y values (using getX() and getY())
  uint16_t getCenterX() const;            // Get current center X value (ADC units)
  uint16_t getCenterY() const;            // Get current center Y value (ADC units)

  // Movement detection methods
  bool movedLeft(); // Rising edge detection
  bool movedRight();
  bool movedUp();
  bool movedDown();
  bool swipedLeft(uint16_t threshold); // Continuous movement detection with threshold in ms
  bool swipedRight(uint16_t threshold);
  bool swipedUp(uint16_t threshold);
  bool swipedDown(uint16_t threshold);
  bool swipedLeft(); // Uses default threshold (500 ms)
  bool swipedRight();
  bool swipedUp();
  bool swipedDown();

  // Button methods
  bool isPressed();
  bool clicked();
  bool released();

  // -----------PRIVATE MEMBERS AND METHODS-----------
  private:

  // Pins
  byte m_pinX;
  byte m_pinY;
  int8_t m_pinButton;

  // ADC parameters
  byte m_analogRes {12}; // in bits : 10 or 12 || Default : 12
  adc_attenuation_t m_adc_atten {ADC_11db}; // in db : 6 or 11 || Default : 11
  uint16_t m_min_adc {0}; // Minimum ADC value based on resolution
  uint16_t m_max_adc {4095}; // Maximum ADC value based on resolution
  uint16_t m_centerX = (m_max_adc+1)/2; // Default center ADC value
  uint16_t m_centerY = (m_max_adc+1)/2; // Default center ADC value

  //Map parameters
  uint16_t m_min_map {0}; // Minimum mapped value
  uint16_t m_max_map {32767}; // Maximum mapped value
  uint16_t m_center_map = (m_max_map+1)/2; // Center mapped value

  // Invertion of axes
  bool m_invertX {false}; // Invert X axis | Default : false
  bool m_invertY {false}; // Invert Y axis | Default : false

  //Deadzone parameters and methods
  dzType m_deadZoneType {CIRCLE}; // Deadzone type : CIRCLE or SQUARE || Default : CIRCLE
  uint16_t m_deadZone = (5 *((m_max_adc+1)/2)) / 100; // Deadzone value in % of half scale || Default : 5% 
  bool isInDeadzoneSquare (int16_t offset) const; // Check if offset is in deadzone square
  bool isInDeadzoneCircle (int16_t offX, int16_t offY) const ; // Check if offset is in deadzone circle
  
  //Multi sampling parameters
  bool m_multiSample {true}; // Enable/Disable multi sampling || Default : enabled
  byte m_sampleCount {4}; // Number of samples for multi sampling || Default : 4
  
  // Cache parameters and method
  uint16_t m_rawX_cache {}; // Cached raw X value
  uint16_t m_rawY_cache {}; // Cached raw Y value
  bool m_X_used {false}; // Flags to track if X have been used since last update
  bool m_Y_used {false}; // Flags to track if Y have been used since last update
  bool m_raw_cache_valid {false}; // Flag to track if cache is valid
  bool m_autoUpdate {true}; // Enable/Disable automatic update of raw values when calling getRawX/getRawY
  void updateCache(); // Update cache if X and Y have been used

  // Movement detection parameters and method
  bool m_backToCenterX {true}; // Flags to track if joystick returned to center
  bool m_backToCenterY {true}; 
  uint16_t m_swipedTreshold {500}; // Default threshold for swipe detection in ms | Default : 500 ms
  void setSwipeThreshold(uint16_t threshold); // Set custom threshold in ms
  uint32_t m_startTime {}; // Time when movement started, reset when swipe is detected or when joystick returns to center

  // Button parameters
  bool m_buttonCurrentState {false}; // Current reading of the button
  bool m_buttonPrevReading {false}; // Previous reading of the button
  bool m_buttonClickedFlag {false}; // Flag to indicate a click event
  bool m_buttonReleasedFlag {false}; // Flag to indicate a release event
  // Debounce parameters
  uint16_t m_debounceDelay {10}; // Debounce delay in ms || Default : 10 ms
  uint32_t m_lastDebounceTime {0}; // Last time the button state changed (in ms)
  // Button update method
  void buttonUpdate(); // Update button state
};

#endif