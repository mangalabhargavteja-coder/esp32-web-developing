# esp32-web-developing

This project is an ESP32-based web server that controls an OLED display to show different facial expressions. The ESP32 connects to WiFi and serves a web page with buttons to change the expression on the OLED screen.

## Features

- Web interface to control facial expressions
- OLED display showing happy, sad, neutral, and surprise faces
- WiFi connectivity for remote control

## Hardware Requirements

- ESP32 board
- SSD1306 OLED display (128x64)
- WiFi network

## Software Requirements

- Arduino IDE with ESP32 board support
- Libraries: WiFi, WebServer, Wire, Adafruit_GFX, Adafruit_SSD1306

## Setup

1. Update the `ssid` and `password` variables with your WiFi credentials.
2. Upload the code to your ESP32.
3. Open the serial monitor to see the IP address.
4. Access the web page at the displayed IP address to control the expressions.