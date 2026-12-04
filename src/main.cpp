#include <Arduino.h>
#include <MPU9250.h>
#include <MotorController.h>

static constexpr uint8_t FR_MOTOR_PIN = 16;
static constexpr uint8_t RR_MOTOR_PIN = 17;
static constexpr uint8_t FL_MOTOR_PIN = 18;
static constexpr uint8_t RL_MOTOR_PIN = 19;

MotorController motorController(FL_MOTOR_PIN, FR_MOTOR_PIN, RL_MOTOR_PIN, RR_MOTOR_PIN);

void setup() {
	motorController.begin();
}

void loop() {
	for (int i : {0, 30, 90, 130, 200, 255}) {
		motorController.setMotorSpeed(RL, i);
		delay(2500);
	}
}