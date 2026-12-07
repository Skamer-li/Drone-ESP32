#include <Arduino.h>
#include <MPU9250.h>
#include <MotorController.h>

static constexpr uint8_t FR_MOTOR_PIN = 16;
static constexpr uint8_t RR_MOTOR_PIN = 17;
static constexpr uint8_t FL_MOTOR_PIN = 18;
static constexpr uint8_t RL_MOTOR_PIN = 19;

static constexpr uint8_t IMU_ADDR = 0x68;

MotorController motorController(FL_MOTOR_PIN, FR_MOTOR_PIN, RL_MOTOR_PIN, RR_MOTOR_PIN);
MPU9250 imu(IMU_ADDR);

void setup() {
	Serial.begin(115200);
	motorController.begin();
	imu.begin();
}

void loop() {
	Serial.printf("Gyro_X = %d\n", imu.getGyroX());
	Serial.printf("Gyro_Y = %d\n", imu.getGyroY());
	Serial.printf("Gyro_Z = %d\n", imu.getGyroZ());

	Serial.printf("Accel_X = %d\n", imu.getAccelX());
	Serial.printf("Accel_Y = %d\n", imu.getAccelY());
	Serial.printf("Accel_Z = %d\n", imu.getAccelZ());
	
	delay(100);
}