#pragma once

#include <Arduino.h>

struct DisplayTextRect
{
  uint8_t x = 0;
  uint8_t y = 0;
  uint8_t w = 0;
  uint8_t h = 0;
  bool drawn = false;
};

class DisplayManager
{
public:
  void begin();
  void update(uint8_t speed, bool clockwise);
  void debugScan();

private:
  bool probeAddress(uint8_t address);
  void initOled(uint8_t address);

  uint8_t i2cAddress = 0x3C;
  uint8_t lastSpeed = 255;
  bool lastClockwise = false;
  DisplayTextRect speedRect;
  DisplayTextRect dirRect;
};
