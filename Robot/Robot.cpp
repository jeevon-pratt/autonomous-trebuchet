#define DEBUG

#include <Arduino.h>            // Arduino Functions

#include "Sensor.hpp"           // Ultrasonic Sensor Functions
#include "Log.hpp"              // Log Printing Functions
#include "Robot.hpp"            // Robot Class and State Enum



// *********
// CONSTANTS
// *********

// Digital Arduino Pins
// --------------------
    
constexpr uint8_t SERVO_PIN_1 = 5;
constexpr uint8_t SERVO_PIN_2 = 6;
constexpr uint8_t SERVO_PIN_3 = 7;
constexpr uint8_t TRIG_PIN    = 12;
constexpr uint8_t ECHO_PIN    = 13; 


// Geometric Constants
// -------------------

constexpr float INITIAL_ARM_LENGTH   = 0.391f;                          // (m)
constexpr float COUNTERWEIGHT_LENGTH = 0.062068f;                       // (m)
constexpr float INITIAL_ARM_ANGLE    = -5.0f * M_PI / 36.0f;            // (-25 degrees)
constexpr float FINAL_ARM_ANGLE      = 43.0f * M_PI / 180.0f;           // (43 degrees)
constexpr float LAUNCH_ANGLE         = (M_PI / 2) - FINAL_ARM_ANGLE;    // (47 degrees)
constexpr float PINION_PITCH_RADIUS  = 0.02f;                           // (m)


// Mass Constants
// --------------

constexpr float PLA_DENSITY        = 1.250e+03;                 // (kg/m^3)
constexpr float ARM_VOLUME         = 5.239e-04;                 // (m^3)
constexpr float ARM_MASS           = PLA_DENSITY * ARM_VOLUME;  // (kg)
constexpr float COUNTERWEIGHT_MASS = 1.0f;                      // (kg)



// **************
// IMPLEMENTATION
// **************

Robot::Robot():
    m_targetDistance { 0.0f },
    m_state          { LOADING_STATE }
{
}



void Robot::Setup()
{
    ROBOT_LOG_DEBUG("Setting Up Robot...\n");

    // To set up servo motors
    m_servo1.Setup(SERVO_PIN_1);
    m_servo2.Setup(SERVO_PIN_2);
    m_servo3.Setup(SERVO_PIN_3);
    
    // To set up the trigger and echo pin of the ultrasonic sensor
    SetSensor(TRIG_PIN, ECHO_PIN);

    // To seed Arduino RNG with an unused analog pin
    randomSeed(analogRead(0));
}



void Robot::Run()
{
    ROBOT_LOG_DEBUG("****NEW LOOP****\n");

    switch(m_state)
    {
    //-------------------------------------------------------------

    case LOADING_STATE:

        // To wind the arm
        RaiseCounterweight();
        break;

    //-------------------------------------------------------------

    case THINKING_STATE:

        //To random target distance
        SetTargetDistance();
        break;

    //-------------------------------------------------------------

    case SCAN_STATE:

        // To rotate base and look for a target at that distance
        Sweep();
        Perceive();
        break;

    //-------------------------------------------------------------

    case FIRE_STATE:

        // To Fire the Projectile
        Release();
        break;

    //-------------------------------------------------------------

    case RESET_STATE:

        // To reset all internal variables
        Reset();
        break;

    // -------------------------------------------------------------

    default:

        // To reset in the case of undefined behavior
        Reset();
        break;

    //-------------------------------------------------------------
    }
}



// ******************
// INTERNAL FUNCTIONS
// ******************

void Robot::RaiseCounterweight()
{
    ROBOT_LOG_DEBUG("Raising Counterweight...\n");

    // Spin until counterweight is completely raised
    m_servo2.RotateTo(180, 5);


    // Transition to thinking state once counterweight is fully raised
    if (m_servo2.Angle() == 180)
        m_state = THINKING_STATE;
}



void Robot::SetTargetDistance()
{
    ROBOT_LOG_DEBUG("Setting Target Distance...\n");

    // Randomized target distance (cm) from uniform integer distribution [1, 100]
    m_targetDistance = static_cast<float>( random(1, 4) );

    // Transition to scanning
    m_state = SCAN_STATE;
}



void Robot::Sweep()
{
    ROBOT_LOG_DEBUG("Sweeping Environment...\n");

    m_servo1.Step(40);
}




void Robot::Perceive()
{
    ROBOT_LOG_DEBUG("Calculating Distance...\n");

    float sensorDistance = CalculateDistance(TRIG_PIN, ECHO_PIN);

    //ROBOT_LOG_DEBUG("Target Distance = ");
    //ROBOT_LOG_DEBUG(m_targetDistance);
    //ROBOT_LOG_DEBUG('\n');

    //ROBOT_LOG_DEBUG("Sensor Distance = ");
    //ROBOT_LOG_DEBUG(sensorDistance);
    //ROBOT_LOG_DEBUG('\n');


    // Target Found Criteria
    // ---------------------

    static constexpr float TOLERANCE = 2.0f;    // centimeters

    // |sensor distance - target distance| <= epsilon
    if ( abs(sensorDistance - m_targetDistance) <= TOLERANCE )
    {
        // To determine the new arm length L from the quadratic equation:
        //
        //      AL^2 + BL + C = 0
        //
        // where the coefficients A, B, and C, are given by:

        float A = ARM_MASS/3 * sensorDistance 
                    - 4 * COUNTERWEIGHT_MASS * COUNTERWEIGHT_LENGTH 
                    * ( sin(FINAL_ARM_ANGLE) - sin(INITIAL_ARM_ANGLE) ) 
                    * cos(LAUNCH_ANGLE) * sin(LAUNCH_ANGLE);

        float B = -ARM_MASS/3 * COUNTERWEIGHT_LENGTH * sensorDistance;
        float C = (ARM_MASS/3 + COUNTERWEIGHT_MASS) * sensorDistance;


        // Applying the quadratic formula:
        float newLength = (-0.5f * B/A) + (0.5f * sqrt(B*B - 4*A*C) / A);


        // If the first solution is not physically possible, the second solution is used:
        if (newLength < INITIAL_ARM_LENGTH)
            newLength = (-0.5f * B/A) - (0.5f * sqrt(B*B - 4*A*C) / A);


        // To calcualte the required prismatic joint extension and pinion angle:
        float extension = newLength - INITIAL_ARM_LENGTH;
        float angle     = (extension / PINION_PITCH_RADIUS) * (180.0f / M_PI);


        // To extend the arm
        m_servo3.RotateTo(angle, 5);

         // To transition to loading state
        m_state = FIRE_STATE;
    }
}



void Robot::Release()
{
    ROBOT_LOG_DEBUG("Releasing Projectile...\n");

    // To stop the servo and allow it to freely rotate
    m_servo2.Stop();

    m_state = RESET_STATE;
}



void Robot::Reset()
{
    ROBOT_LOG_DEBUG("Resetting...\n");

    // To reset winding servo and prismatic joint servo
    m_servo2.Reset();
    m_servo3.Reset();

    // To transition to the thinking state
    m_state = LOADING_STATE;
}