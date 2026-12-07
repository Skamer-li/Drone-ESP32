#include "MPU9250.h"
#include <Arduino.h>
#include <Wire.h>

MPU9250::MPU9250(uint8_t imuAddr) {
    this->imuAddr = imuAddr;
}

void MPU9250::begin() {
    Wire.begin();
    writeRegister(PWR_MGMT_1, 0x00);
}

// private methods

void MPU9250::writeRegister(uint8_t regAddr, uint8_t value) {
    Wire.beginTransmission(imuAddr);
    Wire.write(regAddr);
    Wire.write(value);
    Wire.endTransmission();
}

uint8_t MPU9250::readRegister(uint8_t regAddr) {
    Wire.beginTransmission(imuAddr);
    Wire.write(regAddr);
    Wire.endTransmission();

    Wire.requestFrom(imuAddr, (uint8_t)1);
    return Wire.read();
}

int16_t MPU9250::readGyroAxe(uint8_t registerHighAddr, uint8_t registerLowAddr) {
    uint8_t gyroAxeHigh = readRegister(registerHighAddr);
    uint8_t gyroAxeLow = readRegister(registerLowAddr);
    int16_t rawValue =  (int16_t)((gyroAxeHigh << 8) | gyroAxeLow);
    return rawValue / GYRO_SENSITIVITY;
}

int16_t MPU9250::readAccelAxe(uint8_t registerHighAddr, uint8_t registerLowAddr) {
    uint8_t accelAxeHigh = readRegister(registerHighAddr);
    uint8_t accelAxeLow = readRegister(registerLowAddr);
    return (int16_t)((accelAxeHigh << 8) | accelAxeLow);
}

// public methods

int16_t MPU9250::getGyroX() {
    return readGyroAxe(GYRO_XOUT_H, GYRO_XOUT_L);
}

int16_t MPU9250::getGyroY() {
    return readGyroAxe(GYRO_YOUT_H, GYRO_YOUT_L);
}

int16_t MPU9250::getGyroZ() {
    return readGyroAxe(GYRO_ZOUT_H, GYRO_ZOUT_L);
}

int16_t MPU9250::getAccelX() {
    return readAccelAxe(ACCEL_XOUT_H, ACCEL_XOUT_L);
}

int16_t MPU9250::getAccelY() {
    return readAccelAxe(ACCEL_YOUT_H, ACCEL_YOUT_L);
}

int16_t MPU9250::getAccelZ() {
    return readAccelAxe(ACCEL_ZOUT_H, ACCEL_ZOUT_L);
}

uint8_t MPU9250::whoAmI() {
    return readRegister(WHO_AM_I);
}