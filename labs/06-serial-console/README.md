# 06 - Serial console with `esp_console`

A minimal REPL used to prove that Wokwi's serial monitor handles the ANSI
escape sequences `esp_console` relies on, before migrating the smart-building
management CLI to it.

It registers two commands plus the built-in `help`:

| Command | Behaviour |
|---------|-----------|
| `hello` | Prints a greeting. |
| `ping` | Prints `pong`; `ping now` prints `pong (with argument)`. |
| `help` | Lists the registered commands. |

The prompt is `CoCIS> `. Type in the Wokwi serial monitor to check that
characters echo, Backspace redraws, Up/Down walk history and Tab completes
command names.

## Files

```
main/console_spike.c    REPL setup and command registration
diagram.json            bare ESP32-S3 with UART0 wired to the serial monitor
wokwi.toml              Wokwi firmware paths
```

`esp_console` ships inside ESP-IDF v6, so there are no extra dependencies.

## Run

```sh
idf.py build
```

Open this folder in VS Code with the Wokwi extension and run
`Wokwi: Start Simulator`. The full write-up is in
[`projects/smart-building/docs/serial-console-esp-console.md`](../../projects/smart-building/docs/serial-console-esp-console.md).
