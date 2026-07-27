# STM32 DHT11 Temperature & Humidity Monitor

A temperature and humidity monitoring system built using the STM32 Nucleo-F446RE, a DHT11 sensor, and an SSD1306 OLED display. The project features custom drivers for both the DHT11 sensor and the SSD1306 display written exclusively in C using the STM32 HAL library.

---

## Features

- Reads temperature and humidity from the DHT11 sensor
- Displays real-time readings on a 128×64 SSD1306 OLED
- Custom DHT11 driver using timer-based microsecond delays
- Custom SSD1306 OLED driver over I²C
- Modular driver architecture
- Checksum validation for received sensor data

---

## Hardware Used

- STM32 Nucleo-F446RE
- DHT11 Temperature & Humidity Sensor
- SSD1306 128×64 I²C OLED Display
- Breadboard
- Jumper wires

---

## Project Demo

### Display

![OLED Display](Images/ssd1306_screen.jpg)

### Hardware Setup

![Hardware Setup](Images/hardware_setup.jpg)

---

## Project Structure

```
.
├── Core/
├── Drivers/
├── README.md
├── LICENSE
└── Images/
    ├── oled_display.jpg
    ├── hardware_setup.jpg
```

---

## Software Architecture

```
DHT11
   │
   ▼
Custom DHT11 Driver
   │
Temperature & Humidity
   │
   ▼
Application (main.c)
   │
Formatted Strings
   │
   ▼
Custom SSD1306 Driver
   │
   ▼
OLED Display
```

---

## How It Works

1. TIM2 is configured to provide microsecond timing.
2. The DHT11 driver communicates with the sensor using precise pulse timing.
3. Sensor data is verified using the checksum byte.
4. The readings are converted to strings.
5. The SSD1306 driver updates the display over the I²C interface.

---

## Driver Highlights

### DHT11 Driver

- Timer-based microsecond delays
- Dynamic GPIO direction switching
- Timeout handling
- Checksum verification support

### SSD1306 Driver

- Custom I²C command interface
- Frame buffer implementation
- Text rendering
- Horizontal addressing mode
- Screen refresh function

---

## Future Improvements

- Support additional fonts
- Display icons and graphics
- Port to SPI displays
- Add FreeRTOS support
- Display historical sensor data

---

## Demo

![Hardware Setup](Images/working_gif.gif)

## Author

Nehal Talapalli