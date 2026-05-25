#include <Servo.h>  // Servo Class



class ServoWrapper
{
public:
    // IMPLEMENTATION
    // ==============

    // The constructor  
    ServoWrapper();

    // Attaches pin to servo context
    void Setup(uint8_t pin);

    // Rotates the servo to a specific angle
    // Note: The angle must be positive (between 0 degrees and 180 degrees)
    void RotateTo(uint8_t angle, uint8_t timeDelay);

    // Rotates the servo by a step angle
    // Note: The angle must be positive (between 0 degrees and 180 degrees)
    void Step(uint8_t angle);

    // Stops the servo and allows it to be rotated freely
    // Note: 'Reset' must be called before rotating the servo again
    void Stop();

    // Resets the servo and sets the angle to 0
    void Reset();

    // Returns the current servo angle
    float Angle() const;
    

private:
    // VARIABLES
    // =========

    // Arduino servo context
    Servo m_servo;

    // Servo pin
    uint8_t m_pin;

    // Current servo angle
    uint8_t m_angle;

    // Boolean indicating whether rotation reverses
    bool m_reverse;
};