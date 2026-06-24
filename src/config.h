#pragma once

#include <Arduino.h>

#if defined(BOARD_ESP32S3_DEVKITC_1)
static constexpr uint8_t OLED_SDA = 8;
static constexpr uint8_t OLED_SCL = 9;
static constexpr uint8_t ENC_A = 10;
static constexpr uint8_t ENC_B = 11;
static constexpr uint8_t BTN_CONFIRM = 12;
static constexpr uint8_t BTN_PUSH = 16;
static constexpr uint8_t BTN_BACK = 17;
static constexpr uint8_t MOTOR_PWM = 13;
static constexpr uint8_t MOTOR_IN1 = 14;
static constexpr uint8_t MOTOR_IN2 = 15;
#elif defined(BOARD_ESP32S3_SUPERMINI)
static constexpr uint8_t OLED_SDA = 8;
static constexpr uint8_t OLED_SCL = 9;
static constexpr uint8_t ENC_A = 10;
static constexpr uint8_t ENC_B = 11;
static constexpr uint8_t BTN_CONFIRM = 12;
static constexpr uint8_t BTN_PUSH = 16;
static constexpr uint8_t BTN_BACK = 17;
static constexpr uint8_t MOTOR_PWM = 13;
static constexpr uint8_t MOTOR_IN1 = 14;
static constexpr uint8_t MOTOR_IN2 = 15;
#elif defined(BOARD_DEVKIT_C1)
static constexpr uint8_t OLED_SDA = 21;
static constexpr uint8_t OLED_SCL = 22;
static constexpr uint8_t ENC_A = 32;
static constexpr uint8_t ENC_B = 33;
static constexpr uint8_t BTN_CONFIRM = 27;
static constexpr uint8_t BTN_PUSH = 25;
static constexpr uint8_t BTN_BACK = 26;
static constexpr uint8_t MOTOR_PWM = 14;
static constexpr uint8_t MOTOR_IN1 = 16;
static constexpr uint8_t MOTOR_IN2 = 17;
#elif defined(BOARD_ESP32C3_SUPER_MINI)
static constexpr uint8_t OLED_SDA = 4;
static constexpr uint8_t OLED_SCL = 5;
static constexpr uint8_t ENC_A = 2;
static constexpr uint8_t ENC_B = 3;
static constexpr uint8_t BTN_CONFIRM = 10;
static constexpr uint8_t BTN_PUSH = 7;
static constexpr uint8_t BTN_BACK = 8;
static constexpr uint8_t MOTOR_PWM = 0;
static constexpr uint8_t MOTOR_IN1 = 1;
static constexpr uint8_t MOTOR_IN2 = 6;
#else
#error "Select a supported board macro in platformio.ini"
#endif

static constexpr uint8_t SCREEN_ADDRESS = 0x3D;
static constexpr uint32_t PWM_FREQUENCY = 20000;
static constexpr uint8_t PWM_RESOLUTION = 8;
static constexpr uint8_t PWM_CHANNEL = 0;
static constexpr uint16_t BUTTON_DEBOUNCE_MS = 200;
