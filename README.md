# Motion-activated lighting

**MUET · Measurements and Instrumentation · 2023** · Arduino Uno, PIR sensor and active-low relay

Our team built a light that turns on when a passive infrared sensor detects motion. The timing question I found most interesting was what happens when someone walks past again just before the light is due to switch off.

## Timing example

[Download the ZIP](https://github.com/aamiralimashori/arduino-lights-automation/archive/refs/heads/main.zip), extract it and open **demo.html**. The browser model takes brief input pulses and shows the resulting LED state. No hardware is needed.

[![Pulses at zero and three seconds extend the on period to eight seconds. At five seconds the LED is still on and pin D9 is low.](preview.png)](https://github.com/aamiralimashori/arduino-lights-automation/archive/refs/heads/main.zip)

Try these three checks with the time slider.

| Second pulse | What to look for |
| --- | --- |
| Disabled | A single pulse at 0 s keeps the light on until 5 s. |
| At 3 s | The countdown restarts. At 5 s the light is still on. At 8 s it goes off. |
| At 7 s | The light goes out at 5 s, stays off for two seconds and comes back on until 12 s. |

## Try the sketch

I kept the five-second hold from our course project. This [version of the sketch](motion_light/motion_light.ino) reads the input on every pass through the loop. Every HIGH sample refreshes the timer. A real sensor can stay HIGH for several seconds, so the hold starts from the **last HIGH sample**.

| Signal | Arduino Uno pin | Meaning |
| --- | --- | --- |
| Sensor input | D8 | HIGH indicates motion |
| Relay control | D9 | LOW requests on, HIGH requests off |
| Built-in LED | D13 | Lit while the light is requested on |

For the bench example, use the onboard LED and leave the relay disconnected. To compile with the Arduino AVR board package installed, run

```sh
arduino-cli compile --fqbn arduino:avr:uno motion_light
```

I’d also check how long the sensor holds its output HIGH in a real room. A person who sits still can stop triggering a motion sensor.

[All engineering projects](https://github.com/aamiralimashori/engineering-projects)
