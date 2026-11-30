# ESP32 Medicine Reminder

An ESP32 reminder prototype with scheduled alarms, a real-time clock, an OLED countdown, and a physical acknowledgement button. Blynk provides a remote control view.

**Stage** · Bench prototype

## System overview

```mermaid
flowchart TD
    A["Schedule and real-time clock"] --> B["ESP32 reminder state"]
    B["ESP32 reminder state"] --> C["OLED countdown and alarm"]
    D["Button or Blynk acknowledgement"] --> B["ESP32 reminder state"]
```

## Project notes

- The firmware can synchronize its clock over NTP and keeps the schedule on the device.
- The alarm logic handles acknowledgement and snooze. A DHT sensor provides ambient temperature and humidity readings.

## Components

| Component | Use | Verified model or detail |
| --- | --- | --- |
| DOIT ESP32 DevKit V1 | Reminder controller | PlatformIO esp32doit-devkit-v1 |
| DS3231 | Real-time clock | I2C RTC used in firmware |
| SSD1306 OLED | Countdown and prompts | 128 × 64, I2C address 0x3C |
| DHT11 | Ambient sensing | Temperature and humidity input |
| Buzzer and status LED | Local alarm outputs | Separate GPIO outputs |
| Push button | Acknowledgement and snooze | Input with internal pull-up |

## Pin assignments

| Board | Signal | Pin | Notes |
| --- | --- | --- | --- |
| DOIT ESP32 DevKit V1 | DHT11 data | GPIO4 | Ambient sensor input |
| DOIT ESP32 DevKit V1 | Buzzer | GPIO5 | Output |
| DOIT ESP32 DevKit V1 | Status LED | GPIO18 | Output |
| DOIT ESP32 DevKit V1 | Acknowledgement button | GPIO19 | Input with internal pull-up |
| DOIT ESP32 DevKit V1 | DS3231 RTC and SSD1306 I2C bus | Board default | OLED address 0x3C. The application does not explicitly assign SDA and SCL. |

## Setup and verification

1. Use a dummy reminder close to the current test clock time.
2. Verify the OLED countdown, buzzer and LED, then acknowledge and test snooze with the button.
3. If checking remote controls, use a sandbox dashboard with a fictitious schedule.

## Configuration notes

- This is a prototype reminder. The code and photo do not establish clinical use or reminder reliability.

## Release notes

- The shareable firmware runs locally with a DS3231 clock, screen, button, and alarm. It omits the original Blynk and NTP integrations and uses configurable demonstration reminder times.

## Source files

- [source/platformio.ini](source/platformio.ini)
- [source/src/main.cpp](source/src/main.cpp)

## Project images

![Original bench photo of the ESP32 reminder, OLED countdown, button and buzzer.](assets/media/reminder-bench-prototype.webp)
*Original bench photo of the ESP32 reminder, OLED countdown, button and buzzer.*
