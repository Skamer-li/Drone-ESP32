#pragma once

#include <Arduino.h>

static constexpr int8_t INVALID_PIN = -1;
enum Motor { FL, FR, RL, RR };

class MotorController {
    private:
        uint8_t frontLeftPin;
        uint8_t frontRightPin;
        uint8_t rearLeftPin;
        uint8_t rearRightPin;
        int8_t getMotorPin(Motor motor);
    public:
        MotorController(uint8_t fl, uint8_t fr, uint8_t rl, uint8_t rr);
        void begin();
        void setMotorSpeed(Motor motor, uint8_t speed);
        void setGlobalSpeed(uint8_t speed);
};