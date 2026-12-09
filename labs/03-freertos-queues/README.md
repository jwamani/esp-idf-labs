# 03 - FreeRTOS queues and task notifications

A small temperature monitor built from three tasks that talk to each other:

| Task | Priority | Job |
|------|----------|-----|
| `sensor_task` | 2 | Generates a simulated reading (20-39 C) every 5 s and sends it to a queue. |
| `average_task` | 3 | Takes readings from the queue, averages every 6, and notifies the alarm task when the average is above 30 C. |
| `alarm_task` | 4 | Waits for a direct task notification, then turns the LED on for 10 s. |

The queue is 10 entries deep. The alarm uses `xTaskNotifyGive()` /
`ulTaskNotifyTake()` rather than a second queue.

## Pins

| Signal | ESP32-S3 pin |
|--------|--------------|
| LED    | GPIO 17 (active-low) |

## Files

```
main/main.c                          runnable queue + notification demo
snippets/que.md                      queue priority and stack watermark example
snippets/temperature_queue_example.md  earlier queue-only version
snippets/keypad.md                   4x4 matrix keypad scan with debounce
snippets/timer.md                    FreeRTOS software timer example
```

## Swapping in a snippet

The markdown files are complete `app_main` programs. Copy the code block over
`main/main.c`. The keypad snippet expects a 4x4 keypad wired to the pins listed
at the top of that file, which are not part of the bundled `diagram.json`.

## Run

```sh
idf.py build
```

Open this folder in VS Code with the Wokwi extension and run
`Wokwi: Start Simulator`. Watch the serial monitor for the rolling average and
the alarm messages.
