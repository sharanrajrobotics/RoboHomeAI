# RoboHome AI

ESP32 DevKit V1 local home-automation demonstration dashboard.

## Pins
- Fan servo signal: GPIO 18
- Light servo signal: GPIO 19
- PIR OUT: GPIO 27
- DHT11 DATA: GPIO 4
- INMP441 SCK: GPIO 26, WS: GPIO 25, SD: GPIO 33, L/R: GND

Power the servos from a separate regulated 5V supply and connect grounds together. Do not power servos from ESP32 3.3V. This is a low-voltage tabletop demo, not mains appliance switching.

## Dashboard API
The web files expect GET /api/data to return temperature, humidity, motion, micLevel, cpuMHz, freeHeap, rssi, uptime, ip, fanAngle, lightAngle and lastCommand. Servo control uses POST /api/servo?id=1|2&angle=0..180. Presets are 90 degrees ON and 0 degrees OFF.

## Important
This repository includes the separate HTML, CSS and JavaScript dashboard. Firmware must serve these files from LittleFS/SPIFFS or embed them in the ESP32 sketch. The dashboard does not implement speech recognition by itself. “Hey RoboHome” needs a configured online speech-recognition backend; microphone level monitoring is not speech recognition. Never commit Wi-Fi passwords or API keys. Keep the dashboard on a trusted local network.