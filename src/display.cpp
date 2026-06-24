#include "display.h"

#include <Wire.h>
#include <ssd1306.h>
#include <ssd1306_fonts.h>

#include "config.h"

namespace
{
// printFixedN factor: 0=1x, 1=2x (12x16), 2=4x, 3=8x — see lexus2k/ssd1306 docs
constexpr uint8_t SPEED_FACTOR = 2;
constexpr uint8_t LINE_GAP = 8;

DisplayTextRect makeRect(uint8_t x, uint8_t y, lcduint_t w, lcduint_t h)
{
  DisplayTextRect rect;
  rect.x = x;
  rect.y = y;
  rect.w = static_cast<uint8_t>(w);
  rect.h = static_cast<uint8_t>(h);
  rect.drawn = true;
  return rect;
}

void eraseRect(const DisplayTextRect &rect)
{
  if (!rect.drawn || rect.w == 0 || rect.h == 0)
  {
    return;
  }

  ssd1306_setColor(0);
  ssd1306_fillRect(rect.x, rect.y, rect.x + rect.w - 1, rect.y + rect.h - 1);
  ssd1306_setColor(0xFFFF);
}
} // namespace

void DisplayManager::begin()
{
  Wire.begin(OLED_SDA, OLED_SCL);
  Wire.setClock(100000);

  Serial.printf("OLED I2C pins: SDA=%u SCL=%u\n", OLED_SDA, OLED_SCL);
  debugScan();

  if (probeAddress(SCREEN_ADDRESS))
  {
    Serial.printf("OLED found at configured address 0x%02X\n", SCREEN_ADDRESS);
    initOled(SCREEN_ADDRESS);
  }
  else if (SCREEN_ADDRESS != 0x3C && probeAddress(0x3C))
  {
    Serial.println("Configured OLED address not found, fallback to 0x3C");
    initOled(0x3C);
  }
  else if (SCREEN_ADDRESS != 0x3D && probeAddress(0x3D))
  {
    Serial.println("Configured OLED address not found, fallback to 0x3D");
    initOled(0x3D);
  }
  else
  {
    Serial.printf("OLED not found at configured address 0x%02X, 0x3C, or 0x3D\n", SCREEN_ADDRESS);
    initOled(SCREEN_ADDRESS);
  }
}

void DisplayManager::update(uint8_t speed, bool clockwise)
{
  const bool speedChanged = speed != lastSpeed;
  const bool dirChanged = clockwise != lastClockwise;
  if (!speedChanged && !dirChanged)
  {
    return;
  }

  char speedText[8];
  char directionText[8];

  snprintf(speedText, sizeof(speedText), "%u", speed);
  snprintf(directionText, sizeof(directionText), "%s", clockwise ? "CW" : "CCW");

  lcduint_t baseHeight = 8;
  const lcduint_t speedWidth = ssd1306_getTextSize(speedText, &baseHeight) << SPEED_FACTOR;
  const lcduint_t speedHeight = baseHeight << SPEED_FACTOR;

  lcduint_t dirHeight = 8;
  const lcduint_t dirWidth = ssd1306_getTextSize(directionText, &dirHeight);

  const lcduint_t screenW = ssd1306_displayWidth();
  const lcduint_t screenH = ssd1306_displayHeight();

  const uint8_t speedY = (screenH - (speedHeight + LINE_GAP + dirHeight)) / 2;
  const uint8_t speedX = (screenW - speedWidth) / 2;
  const uint8_t dirY = speedY + speedHeight + LINE_GAP;
  const uint8_t dirX = (screenW - dirWidth) / 2;

  const DisplayTextRect nextSpeedRect = makeRect(speedX, speedY, speedWidth, speedHeight);
  const DisplayTextRect nextDirRect = makeRect(dirX, dirY, dirWidth, dirHeight);

  if (speedChanged)
  {
    eraseRect(speedRect);
    eraseRect(nextSpeedRect);
    ssd1306_printFixedN(speedX, speedY, speedText, STYLE_NORMAL, SPEED_FACTOR);
    speedRect = nextSpeedRect;
  }

  if (dirChanged)
  {
    eraseRect(dirRect);
    eraseRect(nextDirRect);
    ssd1306_printFixed(dirX, dirY, directionText, STYLE_NORMAL);
    dirRect = nextDirRect;
  }

  lastSpeed = speed;
  lastClockwise = clockwise;
}

bool DisplayManager::probeAddress(uint8_t address)
{
  Wire.beginTransmission(address);
  return Wire.endTransmission() == 0;
}

void DisplayManager::initOled(uint8_t address)
{
  i2cAddress = address;
  Serial.printf("Init lexus2k/ssd1306: SDA=%u SCL=%u address=0x%02X\n", OLED_SDA, OLED_SCL, i2cAddress);
  ssd1306_128x64_i2c_initEx(OLED_SCL, OLED_SDA, i2cAddress);
  ssd1306_setFixedFont(ssd1306xled_font6x8);
  ssd1306_setContrast(255);
  ssd1306_displayOn();
  ssd1306_positiveMode();
  ssd1306_clearScreen();
}

void DisplayManager::debugScan()
{
  bool found = false;

  Serial.print("I2C scan:");
  for (uint8_t address = 1; address < 127; address++)
  {
    Wire.beginTransmission(address);
    if (Wire.endTransmission() == 0)
    {
      Serial.printf(" 0x%02X", address);
      found = true;
    }
  }

  if (!found)
  {
    Serial.print(" none");
  }

  Serial.println();
}
