# ESP32-S3 Motor Controller with OLED Encoder

Wiring guide: see `docs/wiring.md`.

## Current Hardware Configuration

This project is currently configured for these PlatformIO environments:

* `esp32-s3-devkitc-1`
* `esp32-s3-supermini`

Both configured ESP32-S3 boards use this current pin map:

| Function | ESP32-S3 GPIO | Module / driver pin |
| --- | ---: | --- |
| OLED SDA | GPIO8 | SDA |
| OLED SCL | GPIO9 | SCL |
| Encoder A | GPIO10 | TRA |
| Encoder B | GPIO11 | TRB |
| Confirm button | GPIO12 | CON / KEY1, set CCW |
| Encoder push | GPIO16 | PSH, toggle direction |
| Back button | GPIO17 | BAK / KEY0, set CW |
| Motor PWM | GPIO13 | TB6612FNG PWMA |
| Motor IN1 | GPIO14 | TB6612FNG AIN1 |
| Motor IN2 | GPIO15 | TB6612FNG AIN2 |

The OLED is an SSD1306 0.96 inch I2C panel on the integrated OLED + rotary board. The firmware uses `lexus2k/ssd1306`, tries `SCREEN_ADDRESS` first, then falls back between `0x3C` and `0x3D`.

The current UI intentionally stays simple:

```text
100
CW
```

The speed value is centered at 2x size. Direction is centered below it. Startup does not run the full-white OLED panel test.

The section below is the original functional brief and may mention older ESP32 / ESP32-C3 examples.

Objective

Develop a PlatformIO project using Arduino framework that controls a DC motor through a TB6612FNG motor driver.

The device has:

* ESP32 DevKit V1
* ESP32-C3 Super Mini (same source code must support both boards)
* SSD1306 OLED 128x64 I2C display
* Rotary Encoder EC11
* Confirm button
* TB6612FNG motor driver
* 12V DC motor

The firmware must provide a simple UI without menus.

⸻

Functional Requirements

Speed Control

Rotary encoder controls motor speed.

Behavior:

* Rotate clockwise → increase speed.
* Rotate counter-clockwise → decrease speed.
* Speed range: 0% to 100%.
* Step size: 1%.

Example:

0%
1%
2%
...
100%

The speed value is immediately applied to the motor.

⸻

Direction Control

The CONFIRM button toggles motor direction.

Behavior:

CW -> CCW
CCW -> CW

Every button press changes direction.

Use software debounce.

Debounce time:

200ms

⸻

OLED Display

The OLED screen must continuously display:

MOTOR CONTROL
Speed: 45%
Direction: CW

or

MOTOR CONTROL
Speed: 45%
Direction: CCW

The display should refresh only when values change.

Avoid unnecessary redraws.

⸻

Motor Driver

Driver:

TB6612FNG

Use only channel A.

Pins:

PWMA
AIN1
AIN2

STBY is permanently HIGH.

⸻

PWM Requirements

Use hardware PWM.

Frequency:

20 kHz

Resolution:

8 bit

Duty cycle mapping:

speedPercent 0..100
=>
pwmValue 0..255

Formula:

map(speedPercent, 0, 100, 0, 255)

⸻

Board Support

The same codebase must support:

ESP32 DevKit V1

OLED_SDA     GPIO21
OLED_SCL     GPIO22
ENC_A        GPIO32
ENC_B        GPIO33
BTN_CONFIRM  GPIO27
MOTOR_PWM    GPIO14
MOTOR_IN1    GPIO16
MOTOR_IN2    GPIO17

⸻

ESP32-C3 Super Mini

OLED_SDA     GPIO4
OLED_SCL     GPIO5
ENC_A        GPIO2
ENC_B        GPIO3
BTN_CONFIRM  GPIO10
MOTOR_PWM    GPIO0
MOTOR_IN1    GPIO1
MOTOR_IN2    GPIO6

Use compile-time board selection.

Example:

#ifdef BOARD_DEVKIT_C1
...
#elif defined(BOARD_ESP32C3_SUPER_MINI)
...
#endif

⸻

PlatformIO Requirements

Framework:

Arduino

Create:

platformio.ini

with two environments:

esp32-devkit-c1
esp32c3-super-mini

Example:

[env:esp32-devkit-c1]
board = esp32doit-devkit-v1
[env:esp32c3-super-mini]
board = esp32-c3-devkitm-1

⸻

Libraries

Required:

lexus2k/ssd1306

Do not use Adafruit SSD1306.

Use:

ssd1306_128x64_i2c_initEx(OLED_SCL, OLED_SDA, SCREEN_ADDRESS)

The firmware scans 0x3C and 0x3D. It tries SCREEN_ADDRESS first, then falls back to the detected SSD1306 address.

⸻

Software Architecture

Project structure:

src/
│
├── main.cpp
├── config.h
├── display.h
├── display.cpp
├── motor.h
├── motor.cpp
├── encoder.h
├── encoder.cpp

⸻

Classes

MotorController

Responsibilities:

* Initialize motor driver.
* Set speed.
* Set direction.
* Apply PWM.

Public API:

class MotorController
{
public:
    void begin();
    void setSpeed(uint8_t speed);
    void toggleDirection();
    uint8_t getSpeed() const;
    bool isClockwise() const;
};

⸻

DisplayManager

Responsibilities:

* Initialize OLED.
* Draw current speed.
* Draw current direction.
* Refresh only when data changes.

Public API:

class DisplayManager
{
public:
    void begin();
    void update(
        uint8_t speed,
        bool clockwise
    );
};

⸻

EncoderManager

Responsibilities:

* Read rotary encoder.
* Detect direction.
* Generate events.

Public API:

enum EncoderEvent
{
    NONE,
    LEFT,
    RIGHT
};

⸻

User Experience

When powered on:

Speed = 0%
Direction = CW

OLED immediately shows status.

Rotating encoder changes speed smoothly.

Pressing CONFIRM instantly reverses motor direction.

No menus.

No configuration screens.

No storage.

No WiFi.

No Bluetooth.

No web interface.

Focus on responsiveness and clean code.

⸻

Acceptance Criteria

The project is accepted when:

* Builds successfully in PlatformIO.
* Supports ESP32 DevKit V1.
* Supports ESP32-C3 Super Mini.
* OLED displays speed percentage.
* OLED displays direction.
* Rotary encoder adjusts speed.
* Confirm button changes direction.
* Motor PWM works correctly.
* Motor direction control works correctly.
* Code is modular and maintainable.
* No blocking delays in loop().
