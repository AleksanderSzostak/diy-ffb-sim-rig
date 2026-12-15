# Pinout

Taken from the pin definitions in each sketch. The prototype was wired by hand,
so this file is the reference until proper wiring diagrams are drawn.

## Force feedback controller (Arduino Pro Micro)

Runs the prebuilt [Arduino-FFB-wheel](https://github.com/ranenbg/Arduino-FFB-wheel)
firmware by ranenbg. Its pin assignments depend on the firmware variant and options
chosen; see that project's documentation.

- Firmware variant / version: _fill in_
- Settings (from `wheel_control`): _fill in or export to this folder_

## Encoder test with display — `firmware/encoder_display` (Pro Micro, board "Arduino Leonardo")

Encoder: AEDR-8300 optical encoder on a CJMCU-83 board.

| Signal | Pro Micro pin |
|--------|---------------|
| Encoder VCC / GND | VCC / GND |
| Encoder CA | 2 |
| Encoder CB | 3 |
| Reset button (to GND, optional) | A2 |

4-digit 7-segment display 5461BS (common anode):

| Display pin | Function | Pro Micro pin |
|-------------|----------|---------------|
| 11 | A | 4 |
| 7 | B | 5 |
| 4 | C | 6 |
| 2 | D | 7 |
| 1 | E | 8 |
| 10 | F | 9 |
| 5 | G | 10 |
| 3 | DP | 16 |
| 12 | Digit 1 | 14 (via 2× 10 kΩ in parallel) |
| 9 | Digit 2 | 15 (via 220 Ω) |
| 8 | Digit 3 | A0 (via 1 kΩ) |
| 6 | Digit 4 | A1 (via 1 kΩ) |

Resistor notes are in the sketch header (`DIGIT_RESISTORS`).

## Encoder resolution test — `firmware/encoder_lpi_test` (Pro Micro)

| Signal | Pro Micro pin |
|--------|---------------|
| Encoder A | 2 |
| Encoder B | 3 |

## Motor driver control — `firmware/motor_controller`

| Signal | Pin | Direction |
|--------|-----|-----------|
| Direction button | 2 | input |
| Brake button | 3 | input |
| Stop button | 4 | input |
| Speed (PWM) | 6 | output → driver |
| Direction | 7 | output → driver |
| Brake | 8 | output → driver |
| Stop | 9 | output → driver |

## Wireless analog link — `firmware/wireless_sender` / `wireless_receiver` (ESP32 ×2, ESP-NOW)

| Signal | ESP32 pin |
|--------|-----------|
| Analog input (0–3.3 V, e.g. potentiometer wiper) | GPIO 32 |

Use `firmware/mac_finder` on the receiver to get the MAC address the sender needs.

## PC input test — `firmware/pc_input_test` (Pro Micro)

| Signal | Pro Micro pin |
|--------|---------------|
| Input (HIGH = sends key F20) | 2 |

## ESP32 Wi-Fi test — `firmware/esp_wifi_test`

| Signal | ESP32 pin |
|--------|-----------|
| LED | GPIO 2 |
| Analog input | GPIO 32 |
