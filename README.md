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
