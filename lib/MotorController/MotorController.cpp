#include "MotorController.h"
#include <Arduino.h>

int8_t MotorController::getMotorPin(Motor motor) {
    switch (motor) {
        case FL:
            return frontLeftPin;
        case FR:
            return frontRightPin;
        case RL:
            return rearLeftPin;
        case RR:
            return rearRightPin;
    }
    return INVALID_PIN;
}

MotorController::MotorController(uint8_t fl, uint8_t fr, uint8_t rl, uint8_t rr) {
    frontLeftPin = fl;
    frontRightPin = fr;
    rearLeftPin = rl;
    rearRightPin = rr;
}

void MotorController::begin() {
    pinMode(frontLeftPin, OUTPUT);
    pinMode(frontRightPin, OUTPUT);
    pinMode(rearLeftPin, OUTPUT);
    pinMode(rearRightPin, OUTPUT);
}

void MotorController::setMotorSpeed(Motor motor, uint8_t speed) {
    int8_t motorPin = getMotorPin(motor);
    if (motorPin == INVALID_PIN) return;
    analogWrite(motorPin, speed);
}

void MotorController::setGlobalSpeed(uint8_t speed) {
    setMotorSpeed(FL, speed);
    setMotorSpeed(FR, speed);
    setMotorSpeed(RL, speed);
    setMotorSpeed(RR, speed);
}