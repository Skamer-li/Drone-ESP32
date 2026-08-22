#pragma once

#include <Arduino.h>

static constexpr uint8_t PWR_MGMT_1 = 0x6B;
static constexpr uint8_t WHO_AM_I = 0x75;

// addresses of registers
static constexpr uint8_t GYRO_XOUT_H = 0x43;
static constexpr uint8_t GYRO_XOUT_L = 0x44;
static constexpr uint8_t GYRO_YOUT_H = 0x45;
static constexpr uint8_t GYRO_YOUT_L = 0x46;
static constexpr uint8_t GYRO_ZOUT_H = 0x47;
static constexpr uint8_t GYRO_ZOUT_L = 0x48;

// gyroscope additional info
static constexpr uint8_t GYRO_SENSITIVITY = 131;

class MPU9250 {
    public:
        MPU9250(uint8_t imuAddr);
        void begin();
        int16_t getGyroX();
        int16_t getGyroY();
        int16_t getGyroZ();
        uint8_t whoAmI();
    private:
        uint8_t imuAddr;
        void writeRegister(uint8_t regAddr, uint8_t value);
        uint8_t readRegister(uint8_t regAddr);
        int16_t readGyroAxe(uint8_t registerHighAddr, uint8_t registerLowAddr);       
};