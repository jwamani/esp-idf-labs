# 05 - Single 7-segment display

Counts 0 to 9 on a single 7-segment display, two seconds per digit. The same
74HC595 shift-out as lab 04, but with a lookup table of segment patterns
instead of arbitrary bytes.

## Pins

| Signal | ESP32-S3 pin | 74HC595 |
|--------|--------------|---------|
| `ds` (data) | GPIO 4 | DS (serial data) |
| `st` (latch) | GPIO 6 | ST_CP (latch clock) |
| `sh` (clock) | GPIO 7 | SH_CP (shift clock) |

## Segment patterns

`digit_patterns[]` holds the common-anode encoding for 0-9: a `0` bit turns the
segment on. Each byte is shifted out most-significant bit first:

```c
gpio_set_level(st, 0);
for (int i = 7; i >= 0; i--) {
    gpio_set_level(sh, 0);
    gpio_set_level(ds, (digit_patterns[n] >> i) & 0x01);
    gpio_set_level(sh, 1);
}
gpio_set_level(st, 1);
```

## Files

```
main/main.c     runnable 0-9 counter
diagram.json    Wokwi circuit (ESP32-S3, 74HC595, 7-segment)
```

## Run

```sh
idf.py build
```

Open this folder in VS Code with the Wokwi extension and run
`Wokwi: Start Simulator`.
