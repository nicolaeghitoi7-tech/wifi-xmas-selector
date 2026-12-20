# Wi-Fi Christmas Song Selector (Raspberry Pi Pico 2 W)

A Wi-Fi-controlled holiday music box and LED display built in C++ using the native Raspberry Pi Pico SDK. The system plays four classic Christmas songs in two-part harmony through dual transistor-driven passive buzzers, drives 4-frame holiday animations on an 8x8 MAX7219 LED matrix, flashes four beat-synchronized LEDs, and supports both smartphone web control and a local hardware pushbutton.

## Prototype

![Breadboard Prototype](images/prototype.jpg)

## Features
- **Dual-Buzzer Harmony:** Two passive buzzers driven on independent RP2350 hardware PWM slices (`GP15` melody + `GP12` harmony/bass).
- **Four Built-In Songs:** *Jingle Bells*, *We Wish You a Merry Christmas*, *All I Want for Christmas Is You* (8-bit arrangement), and *Deck the Halls*.
- **Animated 8x8 Matrix:** Custom 4-frame SPI animations paired to each track (rotating snowflake, opening present, winking snowman, twinkling tree) with Animate, Static, and Off modes.
- **3-State Machine & Non-Blocking Timing:** Explicit `Idle`, `Playing`, and `Paused` operating states managed by `MusicBoxController` using `to_ms_since_boot()` timestamps so audio, animations, debouncing, and HTTP requests never block each other.
- **Wi-Fi Web UI + Local Control:** Serves a mobile-friendly HTTP page on port 80 over 2.4 GHz Wi-Fi (with `PicoXmasBox` AP fallback) alongside a debounced hardware Play/Pause pushbutton on `GP16`.

## Hardware Components
- 1x Raspberry Pi Pico 2 W (RP2350 + CYW43439 Wi-Fi)
- 2x Passive electromagnetic buzzers (Elegoo starter kit)
- 2x S8050 NPN transistors (low-side switches)
- 2x 1N4007 flyback diodes (inductive spike protection across each buzzer)
- 1x MAX7219 8x8 LED dot matrix module
- 4x 5 mm LEDs (Red and Green holiday indicators)
- 1x Tactile pushbutton (uses internal RP2350 pull-up)
- Resistors: 2x 1 kΩ (transistor bases), 2x 220 Ω (5V buzzer current limiting), 4x 220 Ω (LEDs)
- Breadboard, jumper wires, and data-capable micro-USB cable

## GPIO Pin Assignments

| Pico 2 W Pin | GPIO | Component / Signal | Notes |
| :--- | :--- | :--- | :--- |
| Pin 40 | `VBUS` (5V) | Breadboard 5V rail | Powers MAX7219 `VCC` and both buzzer `+` resistors |
| Pin 38 | `GND` | Breadboard GND rail | Common ground for matrix, emitters, LEDs, and button |
| Pin 14 | `GP10` | Holiday LED 1 (Red) | Via 220 Ω resistor to GND |
| Pin 15 | `GP11` | Holiday LED 2 (Green) | Via 220 Ω resistor to GND |
| Pin 16 | `GP12` | Buzzer 2 (Harmony) | PWM Slice 6A → 1 kΩ → S8050 Base |
| Pin 17 | `GP13` | Holiday LED 3 (Red) | Via 220 Ω resistor to GND |
| Pin 19 | `GP14` | Holiday LED 4 (Green) | Via 220 Ω resistor to GND |
| Pin 20 | `GP15` | Buzzer 1 (Melody) | PWM Slice 7B → 1 kΩ → S8050 Base |
| Pin 21 | `GP16` | Play / Pause Button | Active-low to GND (internal pull-up enabled) |
| Pin 22 | `GP17` | MAX7219 `CS` | Manual chip select |
| Pin 24 | `GP18` | MAX7219 `CLK` | Hardware `SPI0 SCK` (1 MHz) |
| Pin 25 | `GP19` | MAX7219 `DIN` | Hardware `SPI0 TX` |

## Software Architecture

The firmware separates hardware I/O from system control logic across dedicated C++ classes:

- **Input Classes:** `Button` (`button.h/.cpp`, 50 ms non-blocking debounce) and `WebServer` (`web_server.h/.cpp`, background lwIP TCP server).
- **Output Classes:** `Buzzer` (`buzzer.h/.cpp`), `MatrixDisplay` (`matrix.h/.cpp`), and `HolidayLeds` (`leds.h/.cpp`).
- **Controller Class:** `MusicBoxController` (`controller.h/.cpp`) coordinates inputs, outputs, boundary validation, and the `Idle` / `Playing` / `Paused` state machine.
- **Data & Config:** `songs.h` (note/harmony structs), `wifi_config.h` (network credentials), and `lwipopts.h` (lwIP stack settings).

## Build and Flash Instructions

### Prerequisites
- Visual Studio Code with the official **Raspberry Pi Pico** extension
- Pico SDK `2.3.1` (target board: `pico2_w`)

### Steps
1. Clone or download this repository and open the folder in VS Code.
2. Open `wifi_config.h` and enter your **2.4 GHz** Wi-Fi SSID and password.
3. In the Raspberry Pi Pico extension sidebar, click **Import Project** (if prompted), confirm the board is set to **`pico2_w`**, and click **Compile Project**.
4. Hold the **BOOTSEL** button on the Pico 2 W while plugging it into USB so it mounts as the `RP2350` drive.
5. Copy `build/wifi_xmas_selector.uf2` onto the `RP2350` drive. The board will reboot automatically.

## Operating Instructions
1. Open the VS Code **Serial Monitor** on the Pico's USB COM port at **115200 baud** (`LF` line ending) right after reboot.
2. Wait for the onboard green LED to turn solid and copy the printed IP address (e.g., `http://192.168.1.42`).
   - *Fallback AP:* If the home network is unavailable, the Pico creates a local hotspot named `PicoXmasBox` (password `holiday123`) reachable at `http://192.168.4.1` using a static IP in `192.168.4.x`.
3. Open `http://<pico-ip>` in a phone or laptop browser on the same Wi-Fi network.
4. Tap any song to start playback, **Pause / Resume** to freeze audio and animation mid-song, **Stop** to return to `Idle`, or toggle matrix and LED modes.
5. Press the physical **GP16 pushbutton** at any time to start playback from `Idle` or toggle between `Playing` and `Paused`.
