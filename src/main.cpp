#include <Arduino.h>

#include "config.h"
#include "display.h"
#include "encoder.h"
#include "motor.h"

MotorController motor;
DisplayManager displayManager;
EncoderManager encoder;

struct ButtonState
{
  explicit ButtonState(uint8_t buttonPin)
      : pin(buttonPin)
  {
  }

  uint8_t pin;
  bool lastState = HIGH;
  uint32_t lastChangeMs = 0;
};

ButtonState confirmButton{BTN_CONFIRM};
ButtonState pushButton{BTN_PUSH};
ButtonState backButton{BTN_BACK};
uint32_t lastEncoderEventMs = 0;
uint32_t lastDebugMs = 0;

uint8_t encoderStep()
{
  const uint32_t now = millis();
  const uint32_t elapsed = now - lastEncoderEventMs;
  lastEncoderEventMs = now;

  if (elapsed < 50)
  {
    return 5;
  }

  if (elapsed < 100)
  {
    return 3;
  }

  if (elapsed < 180)
  {
    return 2;
  }

  return 1;
}

void handleEncoder()
{
  const EncoderEvent event = encoder.read();

  if (event == NONE)
  {
    return;
  }

  const uint8_t speed = motor.getSpeed();
  const uint8_t step = encoderStep();

  if (event == RIGHT)
  {
    motor.setSpeed(speed + step > 100 ? 100 : speed + step);
  }
  else if (event == LEFT)
  {
    motor.setSpeed(speed > step ? speed - step : 0);
  }
}

bool buttonPressed(ButtonState &button)
{
  const bool state = digitalRead(button.pin);
  const uint32_t now = millis();

  if (state != button.lastState && now - button.lastChangeMs >= BUTTON_DEBOUNCE_MS)
  {
    button.lastChangeMs = now;
    button.lastState = state;

    return state == LOW;
  }

  return false;
}

void handleButtons()
{
  if (buttonPressed(backButton))
  {
    motor.setDirection(true);
    Serial.println("BACK: direction CW");
  }

  if (buttonPressed(confirmButton))
  {
    motor.setDirection(false);
    Serial.println("CONFIRM: direction CCW");
  }

  if (buttonPressed(pushButton))
  {
    motor.toggleDirection();
    Serial.println("PUSH: toggle direction");
  }
}

void setup()
{
  Serial.begin(115200);
  // delay(1500);
  // Serial.println("Motor controller booting");

  pinMode(BTN_CONFIRM, INPUT_PULLUP);
  pinMode(BTN_PUSH, INPUT_PULLUP);
  pinMode(BTN_BACK, INPUT_PULLUP);

  motor.begin();
  encoder.begin();
  displayManager.begin();
  displayManager.update(motor.getSpeed(), motor.isClockwise());
}

void loop()
{
  handleEncoder();
  handleButtons();
  displayManager.update(motor.getSpeed(), motor.isClockwise());

  const uint32_t now = millis();
  if (now - lastDebugMs >= 3000)
  {
    lastDebugMs = now;
    Serial.printf("Heartbeat speed=%u direction=%s\n", motor.getSpeed(), motor.isClockwise() ? "CW" : "CCW");
    displayManager.debugScan();
  }
}
