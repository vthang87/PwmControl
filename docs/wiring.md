# Wiring Guide

This project currently supports these PlatformIO environments:

* `esp32-s3-devkitc-1`
* `esp32-s3-supermini`

Both environments use the same firmware pin map in `src/config.h`.

## ESP32-S3 Pin Map

| Function | ESP32-S3 GPIO | Module pin |
| --- | ---: | --- |
| OLED SDA | GPIO8 | SSD1306 SDA |
| OLED SCL | GPIO9 | SSD1306 SCL |
| Encoder A | GPIO10 | EC11 CLK / A |
| Encoder B | GPIO11 | EC11 DT / B |
| Confirm button | GPIO12 | Button signal |
| Encoder push | GPIO16 | EC11 PSH |
| Back button | GPIO17 | Button signal |
| Motor PWM | GPIO13 | TB6612FNG PWMA |
| Motor IN1 | GPIO14 | TB6612FNG AIN1 |
| Motor IN2 | GPIO15 | TB6612FNG AIN2 |

## Integrated OLED + Encoder Module

Your module exposes this 9-pin header:

| Module pin | Meaning | Connect to ESP32-S3 |
| --- | --- | --- |
| `CON` | Confirm key, KEY1, set CCW | GPIO12 |
| `SDA` | OLED I2C data | GPIO8 |
| `SCL` | OLED I2C clock | GPIO9 |
| `PSH` | Encoder push switch, toggle direction | GPIO16 |
| `TRA` | Encoder phase A | GPIO10 |
| `TRB` | Encoder phase B | GPIO11 |
| `BAK` | Back key, KEY0, set CW | GPIO17 |
| `GND` | Ground | GND |
| `VCC` | 3.3V power | 3V3 |

Important: this module documentation says `VCC` is a 3.3V positive power supply. Use `3V3`, not `5V`, for this module.

## OLED SSD1306 0.96 inch I2C

| OLED pin | Connect to |
| --- | --- |
| VCC | 3V3 |
| GND | GND |
| SDA | GPIO8 |
| SCL | GPIO9 |

The firmware currently uses `lexus2k/ssd1306` with `ssd1306_128x64_i2c_initEx(OLED_SCL, OLED_SDA, SCREEN_ADDRESS)`.
It tries the configured `SCREEN_ADDRESS` first, then falls back between `0x3C` and `0x3D` if the scan finds the OLED at the other address.

## Rotary Encoder EC11

| Encoder pin | Connect to |
| --- | --- |
| TRA / A | GPIO10 |
| TRB / B | GPIO11 |
| C / COM | GND |

The firmware enables internal pull-ups for encoder pins. Current firmware map uses `ENC_A = GPIO10`, `ENC_B = GPIO11`.

## Confirm Button

| Button pin | Connect to |
| --- | --- |
| CON / KEY1 | GPIO12 |
| GND | GND |

The firmware enables the internal pull-up and treats button press as `LOW`.

## Back Button

| Button pin | Connect to |
| --- | --- |
| BAK / KEY0 | GPIO17 |
| GND | GND |

The BACK button sets motor direction to `CW`.

## Encoder Push Button

| Button pin | Connect to |
| --- | --- |
| PSH | GPIO16 |
| GND | GND |

The encoder push button toggles motor direction.

## TB6612FNG Motor Driver

Use channel A only.

| TB6612FNG pin | Connect to |
| --- | --- |
| PWMA | GPIO13 |
| AIN1 | GPIO14 |
| AIN2 | GPIO15 |
| STBY | 3V3 |
| VM | Motor supply, for example 12V |
| VCC | 3V3 |
| GND | Common GND with ESP32-S3 and motor supply |
| AO1 / AO2 | DC motor |

Important: ESP32-S3 GND, TB6612FNG GND, and motor power supply GND must be connected together.

## Power Notes

* Power the ESP32-S3 from USB or a stable 5V/3V3 source.
* Power the motor from the motor supply connected to `VM`.
* Do not power the motor from the ESP32-S3 3V3 pin.
* Keep `STBY` tied HIGH to 3V3, as required by the firmware design.

## Upload Commands

```sh
pio run -e esp32-s3-devkitc-1 -t upload
```

```sh
pio run -e esp32-s3-supermini -t upload
```
