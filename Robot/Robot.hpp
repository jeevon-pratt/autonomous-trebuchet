#pragma once

#include "Servo_Wrapper.hpp"    // ServoWrapper Class



// *****************
// ROBOT STATE TYPES
// *****************

/**
 * Enumeration for denoting robot states
 */
enum ROBOT_STATE
{
    LOADING_STATE,    // = 0
    THINKING_STATE,
    SCAN_STATE,
    FIRE_STATE,
    RESET_STATE,

    MAX_ROBOT_STATES
};



// ***********
// ROBOT CLASS
// ***********

class Robot
{
public:
    // IMPLEMENTATION
    // ==============

    // The default constructor
    Robot();

    // Prepares the Arduino board
    void Setup();

    // Main robot function execution
    void Run();


private:
    // INTERNAL FUNCTIONS
    // ==================

     // Spins the stepper motor to raise the counterweight
    void RaiseCounterweight();

    // Sets the randomized target distance
    void SetTargetDistance();

    // Sweeps the environment for a target
    void Sweep();

    // Calculates distance the from the ultrasonic sensor information
    void Perceive();

    // Releases the projectile
    void Release();

    // Resets the robot's internal variables
    void Reset();  


private:
    // Base rotation servo (SG90 Microservo)
    ServoWrapper m_servo1;

    // Winding mechanism servo (SG90 Microservo)
    ServoWrapper m_servo2;

    // Prismatic joint servo (SG90 Microservo)
    ServoWrapper m_servo3;

    // Randomly generated target distance
    float m_targetDistance;

    // Current state of the robot
    ROBOT_STATE m_state;
};