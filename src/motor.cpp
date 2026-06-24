#include "motor.h"

#include "config.h"

void MotorController::begin()
{
  pinMode(MOTOR_IN1, OUTPUT);
  pinMode(MOTOR_IN2, OUTPUT);

  ledcSetup(PWM_CHANNEL, PWM_FREQUENCY, PWM_RESOLUTION);
  ledcAttachPin(MOTOR_PWM, PWM_CHANNEL);

  apply();
}

void MotorController::setSpeed(uint8_t speed)
{
  speedPercent = constrain(speed, 0, 100);
  apply();
}

void MotorController::setDirection(bool clockwiseDirection)
{
  clockwise = clockwiseDirection;
  apply();
}

void MotorController::toggleDirection()
{
  clockwise = !clockwise;
  apply();
}

uint8_t MotorController::getSpeed() const
{
  return speedPercent;
}

bool MotorController::isClockwise() const
{
  return clockwise;
}

void MotorController::apply()
{
  digitalWrite(MOTOR_IN1, clockwise ? HIGH : LOW);
  digitalWrite(MOTOR_IN2, clockwise ? LOW : HIGH);

  const uint8_t pwmValue = map(speedPercent, 0, 100, 0, 255);
  ledcWrite(PWM_CHANNEL, pwmValue);
}
