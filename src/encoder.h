#pragma once

#include <Arduino.h>

enum EncoderEvent
{
  NONE,
  LEFT,
  RIGHT
};

class EncoderManager
{
public:
  void begin();
  EncoderEvent read();

private:
  uint8_t lastState = 0;
  int8_t movement = 0;
};
