# 01 - RGB LED basics

Drives a single RGB LED through red, green and blue, one second per colour,
using plain GPIO output. This is the "hello world" of the course: configure
pins as outputs, then set levels in a loop.

## Pins

| Signal | ESP32-S3 pin |
|--------|--------------|
| Red    | GPIO 10      |
| Green  | GPIO 7       |
| Blue   | GPIO 4       |
| Common | VCC          |

The LED is wired common-anode, so the code drives a pin **low** to turn that
colour on.

## Files

```
CMakeLists.txt      ESP-IDF project file
wokwi.toml          Wokwi firmware paths
diagram.json        Wokwi circuit
main/main.c         runnable demo
```

## Run

```sh
idf.py build
```

Open this folder in VS Code with the Wokwi extension and run
`Wokwi: Start Simulator`. The LED cycles red -> green -> blue.
