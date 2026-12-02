# TOMA-TO

🇬🇧 English | [🇩🇪 Deutsch](README.de.md)

<p align="center">
  <img src="docs/images/photo-device.jpg" alt="The TOMA-TO device" width="520">
</p>

**A small, calm focus timer for the Pomodoro Technique.** TOMA-TO is a physical device that helps you concentrate while learning. It has no apps, no notifications and no blinking numbers. You operate it with one rotary push button, a tomato avatar on an e-paper display gives it character, and a built-in speaker confirms your actions with short sounds instead of a harsh buzzer.

It is a complete open hardware project: custom circuit board, 3D-printable enclosure and the Arduino firmware.

<p align="center">
  <img src="docs/images/poster.jpg" alt="TOMA-TO poster" width="520">
</p>

## Features

- **Pomodoro timer:** focus time (default 25 minutes) and number of intervals (default 4). The break is one fifth of the focus time, so 25 minutes of focus are followed by 5 minutes of break.
- **One-button control:** turn the rotary encoder to change a value, press it to start, long-press to switch between focus time and intervals.
- **Avatar:** a tomato character on the e-paper display, drawn pixel by pixel.
- **Interactive sound:** short sounds for waking up, confirming, pausing, finishing an interval, success, cancelling and going to sleep.
- **Safe cancelling:** a long press pauses the timer and asks "Timer abbrechen?" so nothing is lost by accident.
- **Battery powered:** a 1200 mAh LiPo battery with a battery indicator on the display. After 30 seconds of inactivity the device goes into deep sleep. Press the knob to wake it up.
- **Portable:** compact, light and with an optional strap and carabiner.
- **Replaceable parts:** the components are arranged so that single parts are easy to exchange.
- **Saved settings:** timer settings and volume are kept in the device's flash memory.

The interface text is German ("Fokus", "Pause", "Timer einstellen").

<p align="center">
  <img src="docs/images/photo-timer.png" alt="Setting the timer" height="230">
  <img src="docs/images/photo-focus.png" alt="Focus mode" height="230">
  <img src="docs/images/photo-in-hand.png" alt="TOMA-TO in a hand, sleeping" height="230">
</p>

## Background

TOMA-TO was created between April and July 2025 in the course "Digital/Physical Prototyping" of the master's programme Human Factors at Furtwangen University. The task of the Prototyping Challenge was to develop an interactive prototype on the topic **"Sonic UX - smart everyday helpers with interactive sound"**. The poster is dated 2 July 2025.

## Hardware overview

<p align="center">
  <img src="docs/images/photo-inside.jpg" alt="Inside of TOMA-TO" width="420">
  <img src="docs/images/render-white.png" alt="3D render of the enclosure" width="420">
</p>

### Parts

| Part | Notes |
|---|---|
| Seeed Studio XIAO ESP32-C6 | microcontroller |
| 2.7" e-paper display, 264×176 | Waveshare; driver class in the code: `GxEPD2_270_GDEY027T91` |
| DFPlayer Mini | plays the sounds from the SD card |
| microSD card | 4 GB in the prototype, FAT32 |
| Speaker | a suitable small speaker, connected to the DFPlayer |
| EC11 rotary encoder, 3.3 V | the prototype uses a DFRobot EC11 rotary encoder module |
| LiPo battery, 1200 mAh | fits next to the display plate |
| Custom circuit board | see below. 100 µF capacitor (25 V), 2 × 100 kΩ and 1 × 1 kΩ resistor |
| Heat-set inserts and screws | several different sizes were used, the exact list is not documented yet |

A detailed parts list with links is not available yet. All components of the prototype were soldered by hand. The circuit board was not assembled by a manufacturer.

### Circuit board

The board was designed in **EasyEDA Standard Edition**. Version **V2 is the final version** (with a changed form factor). V1 is kept for reference.

<p align="center">
  <img src="hardware/pcb/pcb-v2.png" alt="Circuit board V2" width="360">
</p>

- Schematic: [`hardware/pcb/schematic.pdf`](hardware/pcb/schematic.pdf) ([PNG](hardware/pcb/schematic.png))
- EasyEDA source files: [`hardware/pcb/easyeda/`](hardware/pcb/easyeda/)
- To open them in EasyEDA Standard, choose *File → Open → EasyEDA...* and select a `.json` file. There you can also generate the Gerber files for manufacturing (Gerber files are not included yet).
- KiCad (version 6 or newer) can import EasyEDA Standard files via *File → Import → Non-KiCad Project*. This conversion has not been tried for this project, so check the result before you use it.

### Pin assignment

| Function | GPIO |
|---|---|
| E-paper BUSY / RST / DC / CS / CLK / DIN | 23 / 22 / 21 / 20 / 19 / 18 |
| Rotary encoder CLK / DT / switch | 4 / 1 / 2 |
| DFPlayer TX / RX (ESP32 side) | 16 / 17 |
| Battery voltage (via voltage divider) | 0 |

The same values are defined in [`config.h`](firmware/toma-to_v3/config/config.h).

### Enclosure (3D printing)

Print every part once (the carabiner is optional). Use heat-set inserts and screws to assemble it. Several different sizes of heat-set inserts were used in the case. The colour is up to you. The STL files were made with Shapr3D.

| File | Purpose |
|---|---|
| [`case.stl`](hardware/enclosure/case.stl) | main housing with openings for display, knob and speaker |
| [`knob.stl`](hardware/enclosure/knob.stl) | the large rotary knob (the orange wheel) |
| [`display_battery_plate.stl`](hardware/enclosure/display_battery_plate.stl) | holds the display in place and has a slot where the LiPo battery is pushed in and secured |
| [`speaker_holder.stl`](hardware/enclosure/speaker_holder.stl) | fixes the speaker in its place |
| [`encoder_shield.stl`](hardware/enclosure/encoder_shield.stl) | covers the area around the encoder, so it looks neat (black in the prototype) from behind or through a transparent back plate |
| [`back_plate_strap.stl`](hardware/enclosure/back_plate_strap.stl) | back plate with slots for a strap, so you can attach a carabiner |
| [`carabiner.stl`](hardware/enclosure/carabiner.stl) | optional printable carabiner for carrying the device on the strap |

<p align="center">
  <img src="docs/images/wireframe.png" alt="Wireframe of the enclosure" width="420">
</p>

## Firmware

The firmware is an Arduino sketch for the XIAO ESP32-C6. It was tested by the author on the finished device.

1. Install the [Arduino IDE](https://www.arduino.cc/en/software) and add the board package **esp32 by Espressif Systems** with the board **XIAO_ESP32C6**.
2. Install these libraries with the Library Manager: **GxEPD2** (with Adafruit GFX Library), **OneButton** and **DFRobotDFPlayerMini**. The exact library versions used by the author were not recorded, so use current versions.
3. Open [`firmware/toma-to_v3/toma-to_v3.ino`](firmware/toma-to_v3/toma-to_v3.ino), select the board and the port and upload it.
4. Prepare the SD card as described in [`firmware/sd-card/`](firmware/sd-card/README.md).

The source files of the avatar and icon bitmaps are in [`firmware/assets-src/`](firmware/assets-src/).

## Credits and licenses

- **Code, firmware and bitmap data** (including the avatars, icons and the title font, which I drew myself in Aseprite): [MIT License](LICENSE).
- **Hardware** (circuit board and enclosure): [CERN Open Hardware Licence Version 2 - Permissive](hardware/LICENSE).
- **Documentation images** (`docs/`): all rights reserved, see [LICENSE-ASSETS.md](LICENSE-ASSETS.md).
- **Sounds:** based on audio packs by [Kenney](https://kenney.nl/assets/category:Audio) (CC0), see [`firmware/sd-card`](firmware/sd-card/README.md).
- **Bubble font:** `Bubble8pt7b.h` comes from a library under the MIT license. According to the author, the exact source was not documented.
- **Libraries:** GxEPD2, OneButton and DFRobotDFPlayerMini have their own licenses. For example, GxEPD2 is licensed under the GPL-3.0, which matters if you distribute compiled firmware.
- *The Pomodoro Technique®* is a registered trademark of Francesco Cirillo. This project is not affiliated with or endorsed by him.

Created by Robin Mayer.
