#pragma once

#include <Arduino.h>

class MotorController
{
public:
  void begin();
  void setSpeed(uint8_t speed);
  void setDirection(bool clockwiseDirection);
  void toggleDirection();
  uint8_t getSpeed() const;
  bool isClockwise() const;

private:
  void apply();

  uint8_t speedPercent = 0;
  bool clockwise = true;
};
