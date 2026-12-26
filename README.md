# ESP32-Wifi

Computer Networks assignment demonstrating an ESP32 configured as a Wi-Fi access point.

## Overview

The ESP32 hosts its own Wi-Fi network and serves a styled web page about 6G at `192.168.4.1`. Multiple users can connect to the access point and load the page at the same time.

## Features

- ESP32 Wi-Fi access point (soft AP mode)
- Built-in web server serving a styled HTML page
- Support for multiple connected users
- LED control from the web page

## How to Run

1. Open `ESP32_6G_WebServer_LED_GPIO2.ino` in the Arduino IDE.
2. Select your ESP32 board and port, then upload the sketch.
3. Connect to the ESP32 Wi-Fi network from your phone or laptop.
4. Open `192.168.4.1` in a browser to view the hosted page.

## Tech Stack

- C++ (Arduino framework)
- ESP32
- HTML/CSS served from the device
