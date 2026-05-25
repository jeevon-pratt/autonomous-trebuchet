#define DEBUG

#include "Log.hpp"      // Log Printing Functions
#include "Robot.hpp"    // Robot Class



// ****************
// GLOBAL VARIABLES
// ****************

// Robot Instance
Robot g_robot;



// *********
// MAIN CODE
// *********

void setup()
{
    // To set up debug logging
    ROBOT_LOG_SETUP(9600);

    // To prepare the Arduino board
    g_robot.Setup();
}



void loop()
{
    g_robot.Run();
}