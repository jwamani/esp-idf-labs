# CoCIS Smart Access & Environmental Control System

A hub-and-spoke building system for one entrance and two lecture rooms, built
with three ESP32-S3 boards talking over MQTT. It combines RFID access control
with occupancy-driven lighting.

## What runs where

| Folder | Wokwi workspace | Role |
|--------|-----------------|------|
| project root | `diagram.json` | **Entrance hub** - two MFRC522 RFID readers, two door servos, door LEDs, 16x2 LCD, SD card, serial console |
| [`rooms/`](rooms) | `rooms/diagram.json` | **Room terminal** - PIR motion, ultrasonic distance, LDR, light LED |
| [`sim/node2/`](sim/node2), [`sim/master/`](sim/master) | own diagrams | Legacy workspaces from the earlier multi-node MQTT demo; not used by the building system |

The hub owns all shared state (users, who is inside, schedule, override, room
table, logs). Room terminals own only their local sensors and light, publish
occupancy/light status, and follow the building state published by the hub over
MQTT. This single-writer design is what keeps the system consistent without
distributed locking.

## Configuration

Each firmware has its own `main/app_config.h`:

```c
#define WIFI_SSID "Wokwi-GUEST"
#define MQTT_BROKER_URI "mqtt://broker.emqx.io:1883"
#define TOPIC_ROOMS_BASE "cocis-g1/rooms"
#define TOPIC_HUB "cocis-g1/building"
```

The public broker is a shared test service - anyone can read the topics. If you
run this alongside other people, change the `cocis-g1` prefix in both
`app_config.h` files. To use a local broker instead, point `MQTT_BROKER_URI` at
it (see [`mosquitto.conf`](mosquitto.conf) for a starting config).

## Build and run

The hub:

```sh
cd projects/smart-building
idf.py build
```

Then open this folder in VS Code with the Wokwi extension and run
`Wokwi: Start Simulator`. The SD-card contents are written back to
[`sdcard/`](sdcard) when the simulation stops.

A room terminal:

```sh
cd projects/smart-building/rooms
idf.py build
```

Then open `rooms/` as its own workspace and start the simulator. The room
number is the last byte of the MAC address set in `diagram.json` (`...:01` is
room 1). To simulate a second room, copy the workspace and change the last MAC
byte to `02`.

The hub and room workspaces can run in separate VS Code windows at the same
time; both connect to the same broker.

### Legacy multi-node demo

`sim/node2/` and `sim/master/` were workspaces for the earlier generic MQTT
demo. `sync_sims.py` copies the hub build into their `build/` folders if you
want to run them. They are kept for reference and are not required for the
smart-building system.

## Documentation

- [System operation report](docs/system-operation-report.md)
  ([PDF](docs/system-operation-report.pdf)) - design decisions, architecture,
  MQTT protocol, access and lighting flows, storage, synchronisation.
- [Serial console design](docs/serial-console-esp-console.md) - why the
  management CLI moved to `esp_console`.
- Architecture diagrams: [`docs/1-system-overview.svg`](docs/1-system-overview.svg),
  [`docs/2-hub-internals.svg`](docs/2-hub-internals.svg),
  [`docs/3-access-flow.svg`](docs/3-access-flow.svg),
  [`docs/4-room-states.svg`](docs/4-room-states.svg),
  [`docs/5-message-flow.svg`](docs/5-message-flow.svg).

## Firmware layout

The hub firmware in [`main/`](main) is split by responsibility:

| File | Responsibility |
|------|----------------|
| `app_main.c` | Startup and task wiring |
| `net.c` | Wi-Fi, MQTT, topics |
| `access_ctrl.c`, `rfid_reader.c`, `door_ctrl.c` | Entrance access flow |
| `building.c`, `rooms.c`, `occupancy.c` | Building state and room table |
| `storage.c` | SD card and logging |
| `management*.c` | Serial management console |
| `lcd_i2c.c` | LCD output |
