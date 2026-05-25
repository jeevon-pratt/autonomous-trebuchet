#include <Arduino.h>             // delay Function

#include "Servo_Wrapper.hpp"     // ServoWrapper Class



// **************
// IMPLEMENTATION
// **************

ServoWrapper::ServoWrapper():
    m_angle   { 0 },
    m_reverse { false }
{
}



void ServoWrapper::Setup(uint8_t pin)
{
    m_pin = pin;

    m_servo.attach(m_pin);

    // To ensure that the servo starts at the 0 position
    m_servo.write(0);
}



void ServoWrapper::RotateTo(uint8_t angle, uint8_t timeDelay)
{
    // Clamp destination within servo mechanical bounds
    if (angle > 180)
        angle = 180;

    if (m_angle > angle)
    {
        m_reverse = true;

        for (; m_angle > angle; --m_angle)
        {
            m_servo.write(m_angle);
            delay(timeDelay);
        }
    }
    else if (m_angle < angle)
    {
        m_reverse = false;

        for (; m_angle < angle; ++m_angle)
        {
            m_servo.write(m_angle);
            delay(timeDelay);
        }
    }
}



void ServoWrapper::Step(uint8_t stepAngle)
{
    if (m_reverse)
    {
        // To move towards 0 degrees

        if (m_angle <= stepAngle)
        {
            m_angle = 0;
            m_reverse = false;
        }
        else
            m_angle -= stepAngle;
    }
    else
    {
         // To move towards 180 degrees

        if (m_angle + stepAngle >= 180)
        {
            m_angle = 180;
            m_reverse = true;
        }
        else
            m_angle += stepAngle;
    }

    m_servo.write(m_angle);
}



void ServoWrapper::Stop()
{
    // To detach the servo pin
    m_servo.detach();
}



void ServoWrapper::Reset()
{    
    // To reattach pin if necessary
    if (!m_servo.attached())
        m_servo.attach(m_pin);


    // To set the servo back to the 0 angle
    m_angle = 0;

    m_servo.write(m_angle);
}



float ServoWrapper::Angle() const
{
    return m_angle;
}
