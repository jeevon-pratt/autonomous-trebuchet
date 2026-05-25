#include <Arduino.h>       // Arduino Functions

#include "Sensor.hpp"      // Ultrasoni Sensor Class



// **************
// IMPLEMENTATION
// **************

void SetSensor(uint8_t trigPin, uint8_t echoPin)
{
     // To set up ultrasonic sensor
    pinMode(trigPin, OUTPUT);
    pinMode(echoPin, INPUT);
}



float CalculateDistance(uint8_t trigPin, uint8_t echoPin)
{
    static constexpr float SPEED_OF_SOUND = 0.0343f;    // (cm/ms)

    // To ensure that the trigger pin is cleared
    digitalWrite(trigPin, LOW);
    delayMicroseconds(2);

    // To emit a high-frequency sound wave
    digitalWrite(trigPin, HIGH);
    delayMicroseconds(10);

    // To reset the trigger pin
    digitalWrite(trigPin, LOW);


    // To measure the duration of the pulse on the echo pin
    // (timeout: ~25,000 µs)
    unsigned long echoTime = pulseIn(echoPin, HIGH, 25000UL);

    // The sound travels to the object and is reflected back.
    // Thus, distance = speed * (0.5 * echo time);
    float distance = SPEED_OF_SOUND * (0.5f * echoTime); // In centimeters

    return distance;
}