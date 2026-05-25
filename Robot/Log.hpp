#pragma once

#include <Arduino.h>    // Serial printing functions



// ***********************
// LOGGING MACRO FUNCTIONS
// ***********************

/**
 *  Debug macro functions for logging (disabled during operation)
 */
#ifdef DEBUG

    // Sets up log serial printing
    #define ROBOT_LOG_SETUP(baud) \
        Serial.begin(baud)

    // Logs debug message
    #define ROBOT_LOG_DEBUG(message) \
        Serial.print(message)

#else
    
    #define ROBOT_LOG_SETUP(baud)
    #define ROBOT_LOG_DEBUG(message)

#endif