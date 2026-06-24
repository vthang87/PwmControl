#include "encoder.h"

#include "config.h"

namespace
{
uint8_t readEncoderState()
{
  return (digitalRead(ENC_A) << 1) | digitalRead(ENC_B);
}

int8_t transitionDelta(uint8_t previous, uint8_t current)
{
  static constexpr int8_t table[16] = {
      0, -1, 1, 0,
      1, 0, 0, -1,
      -1, 0, 0, 1,
      0, 1, -1, 0};

  return table[(previous << 2) | current];
}
}

void EncoderManager::begin()
{
  pinMode(ENC_A, INPUT_PULLUP);
  pinMode(ENC_B, INPUT_PULLUP);
  lastState = readEncoderState();
}

EncoderEvent EncoderManager::read()
{
  const uint8_t currentState = readEncoderState();
  if (currentState == lastState)
  {
    return NONE;
  }

  movement += transitionDelta(lastState, currentState);
  lastState = currentState;

  if (movement >= 4)
  {
    movement = 0;
    return RIGHT;
  }

  if (movement <= -4)
  {
    movement = 0;
    return LEFT;
  }

  return NONE;
}
