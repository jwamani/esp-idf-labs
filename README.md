# ESP32-S3 Embedded Systems Coursework

[![License: MIT](https://img.shields.io/badge/license-MIT-blue.svg)](LICENSE)

Coursework from an embedded systems unit: six self-contained ESP-IDF/Wokwi lab
projects, plus the full CoCIS smart access and environmental control system
built as a group project.

Every folder is an independent ESP-IDF project. Open the folder you want in
VS Code, build it, and run it in the Wokwi simulator.

## Layout

```
labs/
  01-rgb-leds/              GPIO output, RGB LED
  02-interrupts-and-lcd/    GPIO interrupts, HD44780 LCD
  03-freertos-queues/       queues, task notifications, timers
  04-multiplexed-7segment/  74HC595, 4-digit multiplexing
  05-single-7segment/       74HC595, segment lookup table
  06-serial-console/        esp_console REPL spike
projects/
  smart-building/           hub + room terminals, MQTT, docs and report
```

## Labs

| Lab | What it demonstrates | Hardware |
|-----|----------------------|----------|
| [01 - RGB LEDs](labs/01-rgb-leds) | Configuring GPIO outputs and cycling a colour LED | RGB LED |
| [02 - Interrupts and LCD](labs/02-interrupts-and-lcd) | GPIO interrupts, ISRs, bit-banged HD44780 LCD | 16x2 LCD, pushbutton, LED |
| [03 - FreeRTOS queues](labs/03-freertos-queues) | Producer/consumer tasks, queues, direct notifications | LED |
| [04 - Multiplexed 7-segment](labs/04-multiplexed-7segment) | Shifting bytes into a 74HC595 and selecting digits | 74HC595, 4-digit display |
| [05 - Single 7-segment](labs/05-single-7segment) | Segment patterns and a 0-9 counter | 74HC595, 1-digit display |
| [06 - Serial console](labs/06-serial-console) | `esp_console` REPL with commands and line editing | UART0 |

Each lab has its own README with pin assignments, a description of the code,
and a `snippets/` folder where applicable.

### Snippets

Some labs keep complete alternative `app_main` programs in `snippets/*.md`
(e.g. a keypad scanner, a FreeRTOS timer, an LCD driver). To try one, copy the
code block over `main/main.c` in that lab, check the pin `#define`s against the
Wokwi wiring, then build and run. `main/main.c` is always the runnable version
that matches the bundled `diagram.json`.

## Build and run

Requirements:

- [ESP-IDF](https://docs.espressif.com/projects/esp-idf/en/latest/esp32s3/get-started/)
  v5.2 or newer (lab 06 uses `esp_console`, which ships with ESP-IDF v6)
- VS Code with the Espressif IDF and Wokwi extensions
- All labs target the **ESP32-S3**; each has an `sdkconfig.defaults` that sets
  the target

```sh
cd labs/03-freertos-queues
idf.py build
```

Then run `Wokwi: Start Simulator` from the command palette. Wokwi reads
`diagram.json` and `wokwi.toml` from the same folder.

`build/`, `managed_components/` and `sdkconfig` are generated locally and are
not committed.

## Smart building project

[`projects/smart-building`](projects/smart-building) is a hub-and-spoke system
for one building entrance and two lecture rooms, running on three ESP32-S3
boards over MQTT:

- **Entrance hub** — RFID access control, door servos, LCD, SD-card logging,
  schedule and emergency override, serial management console.
- **Room terminals** — PIR/ultrasonic/LDR sensors, local lighting, occupancy
  reporting.

The hub owns all shared state; rooms are data sources and follow the building
state published by the hub. The project includes the hub firmware at the
project root, room firmware in `rooms/`, extra Wokwi workspaces in `sim/`, and
full documentation in `docs/`:

- [System operation report](projects/smart-building/docs/system-operation-report.md)
  ([PDF](projects/smart-building/docs/system-operation-report.pdf))
- [Serial console design write-up](projects/smart-building/docs/serial-console-esp-console.md)
- Architecture diagrams (`docs/*.svg`)

See [`projects/smart-building/README.md`](projects/smart-building/README.md)
for the multi-workspace simulation setup.

## Notes

- The public MQTT broker used by the smart-building project (`broker.emqx.io`)
  is a test broker. Do not send secrets through it.
- Source code is laid out for the Wokwi simulator; pin numbers refer to the
  ESP32-S3 devkit and match each `diagram.json`.

## Contributors

- [Wamani Joshua (@jwamani)](https://github.com/jwamani)
- [Precious Namugerwa (@p2k3)](https://github.com/p2k3)
- [Namutebi Sulaina Luwambya (@Sueeeee21)](https://github.com/Sueeeee21)
- [Benjamin Mungi (@Benjamin-Mungi)](https://github.com/Benjamin-Mungi)
- [Esther Mutoni (@esthermutoni)](https://github.com/esthermutoni)

## License

Released under the [MIT License](LICENSE).
