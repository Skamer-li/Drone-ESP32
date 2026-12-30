#include "MPU9250.h"
#include <Arduino.h>
#include <Wire.h>
#include <functional>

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

float MPU9250::readGyroAxe(uint8_t registerHighAddr, uint8_t registerLowAddr) {
    uint8_t gyroAxeHigh = readRegister(registerHighAddr);
    uint8_t gyroAxeLow = readRegister(registerLowAddr);
    int16_t rawValue =  (int16_t)((gyroAxeHigh << 8) | gyroAxeLow);
    return (float)rawValue / (float)GYRO_SENSITIVITY;
}

int16_t MPU9250::readAccelAxe(uint8_t registerHighAddr, uint8_t registerLowAddr) {
    uint8_t accelAxeHigh = readRegister(registerHighAddr);
    uint8_t accelAxeLow = readRegister(registerLowAddr);
    return (int16_t)((accelAxeHigh << 8) | accelAxeLow);
}

// public methods

void MPU9250::calibrateSensor() {
    Serial.println("Calibrating the Gyro: Keep Completely Stationary");
    delay(1000);

    for (int i = 0; i < CALIBRATION_ITERATIONS; i++) {
        gyroCalibrationX += getGyroX();
        gyroCalibrationY += getGyroY();
        gyroCalibrationZ += getGyroZ();
        delay(CALIBRATION_INTERVAL);
    }

    gyroCalibrationX /= (float)CALIBRATION_ITERATIONS;
    gyroCalibrationY /= (float)CALIBRATION_ITERATIONS;
    gyroCalibrationZ /= (float)CALIBRATION_ITERATIONS;

    Serial.printf("Calibration was successful\nAvX = %f\nAvY = %f\nAvZ = %f\n", gyroCalibrationX, gyroCalibrationY, gyroCalibrationZ);
}

float MPU9250::getGyroX() {
    return readGyroAxe(GYRO_XOUT_H, GYRO_XOUT_L);
}

float MPU9250::getGyroY() {
    return readGyroAxe(GYRO_YOUT_H, GYRO_YOUT_L);
}

float MPU9250::getGyroZ() {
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

// The function must be in loop()
void MPU9250::calculateAngles() {
    if (startTime == 0) {
        startTime = micros();
    }

    float dtS = (float)(micros() - startTime) / (float)1e6;

    pitchG += (getGyroX() - gyroCalibrationX) * dtS;
    rollG += (getGyroY() - gyroCalibrationY) * dtS;
    yawG += (getGyroZ() - gyroCalibrationZ) * dtS;

    startTime = micros();
}

float MPU9250::getPitchG() {
    return pitchG;
}

float MPU9250::getRollG() {
    return rollG;
}

float MPU9250::getYawG() {
    return yawG;
}

uint8_t MPU9250::whoAmI() {
    return readRegister(WHO_AM_I);
}