#pragma once



// Initializes the trigger pin and echo pin of the ultrasonic sensor
void SetSensor(uint8_t trigPin, uint8_t echoPin);

// Calculates the distance from the ultrasonic sensor
float CalculateDistance(uint8_t trigPin, uint8_t echoPin);