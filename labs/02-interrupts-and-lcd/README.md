# 02 - Interrupts and an HD44780 LCD

Two related exercises:

1. A GPIO interrupt toggles an LED while a FreeRTOS task blinks it.
2. Driving a 16x2 HD44780 LCD from GPIO (bit-banged, 4-bit mode).

## Pins used by the runnable demo

| Signal | ESP32-S3 pin |
|--------|--------------|
| LED    | GPIO 17      |
| Button | GPIO 18      |

The button is wired active-low with an internal pull-up and triggers on the
falling edge.

## Files

```
main/main.c                  runnable interrupt + blink demo
snippets/btn_interrupt.md    minimal button ISR example
snippets/lcd.md              HD44780 LCD driver examples (8-bit and 4-bit)
diagram.json                 Wokwi circuit (board, LCD, LED, button)
diagram-button-only.json     alternate circuit for the button-only snippet
```

## Swapping in a snippet

The markdown files are complete `app_main` programs. Copy the code block over
`main/main.c`, then build and run. Check the pin `#define`s in the snippet
against the Wokwi wiring before running - the LCD examples use different pin
sets.

## Run

```sh
idf.py build
```

Open this folder in VS Code with the Wokwi extension and run
`Wokwi: Start Simulator`.
