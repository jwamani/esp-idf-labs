# 04 - Shift register and digit multiplexing

Shifts a byte out to a 74HC595 and uses the register's outputs to drive a
7-segment display, then selects one of four digits at a time. This is the
classic way to drive many outputs from three GPIO pins.

## Pins

| Signal | ESP32-S3 pin | 74HC595 / display |
|--------|--------------|-------------------|
| `ds` (data) | GPIO 4 | DS (serial data) |
| `sh` (clock) | GPIO 7 | SH_CP (shift clock) |
| `st` (latch) | GPIO 6 | ST_CP (latch clock) |
| `DIG1` | GPIO 11 | digit 1 enable |
| `DIG2` | GPIO 10 | digit 2 enable |
| `DIG3` | GPIO 13 | digit 3 enable |
| `DIG4` | GPIO 14 | digit 4 enable |

## How it works

For each of the four bytes in `n[]`:

1. Pull the latch (`st`) low.
2. For bits 7 down to 0: set `ds`, pulse `sh` high. This shifts the byte into
   the 74HC595.
3. Pull the latch high to copy the shift register to the output pins.
4. Enable one digit, wait one second, then disable it.

The one-second dwell makes the multiplexing obvious on purpose. A real display
would switch digits every few milliseconds so persistence of vision shows all
four at once.

## Files

```
main/main.c     runnable shift-out and digit-select demo
diagram.json    Wokwi circuit (ESP32-S3, 74HC595, 7-segment)
```

## Run

```sh
idf.py build
```

Open this folder in VS Code with the Wokwi extension and run
`Wokwi: Start Simulator`.
