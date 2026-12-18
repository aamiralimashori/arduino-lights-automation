# Motion-activated lighting

**MUET · Measurements and Instrumentation team project · 2023**

A passive infrared (PIR) sensor detects movement. An Arduino Uno switches an active-low relay and lights the onboard LED. The interesting part of the exercise was deciding what should happen when someone moves again just before the light turns off.

## Try the sketch

Open [motion_light.ino](motion_light/motion_light.ino) in the Arduino IDE and select **Arduino Uno**. For a bench demonstration, use the onboard LED as the output and leave the relay disconnected. Use only a compatible low-voltage sensor signal at D8.

| Connection | Pin | Meaning |
| --- | --- | --- |
| PIR output | D8 | HIGH when motion is detected |
| Relay control | D9 | LOW requests on, HIGH requests off |
| Built-in LED | D13 | Lit while the output is active |

To compile from the repository root with the Arduino AVR board package installed, run

```sh
arduino-cli compile --fqbn arduino:avr:uno motion_light
```

## Timing example

| Elapsed time | Input | Expected LED state |
| --- | --- | --- |
| 0 s | Brief motion | On |
| 3 s | Motion again | On, five-second timer restarts |
| 5 s | No more motion | Still on |
| 8 s | No more motion | Off |

This cleaned-up version keeps the five-second hold from the course sketch. It checks the input on each pass through the loop instead of waiting in a blocking loop. Each HIGH sample extends the hold, and unsigned elapsed-time arithmetic handles timer rollover.

A PIR sensor detects motion. A person sitting still may stop triggering it, and some modules hold their output HIGH for several seconds after movement ends.

[All engineering projects](https://github.com/aamiralimashori/engineering-projects)
