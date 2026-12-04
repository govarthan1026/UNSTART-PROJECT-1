# UNSTART-PROJECT-1
# Arduino LDR Night Light

A Level 1 embedded-systems warm-up: read **one sensor** (an LDR) and drive **one output** (an LED) in response.
When the room gets dark the LED turns on; when it is bright the LED turns off.

Built for an Arduino Uno. It also runs in the Tinkercad Circuits simulator, so no physical hardware is needed.

## What it does

1. Reads the LDR (light sensor) on `A0` every 200 ms.
2. Compares the reading with two thresholds.
3. Switches the LED on `D2` on or off.
4. Prints each reading and the LED state to the Serial Monitor.

## Components

| Qty | Part |
|----|------|
| 1 | Arduino Uno |
| 1 | LDR (photoresistor) |
| 1 | 10 kΩ resistor |
| 1 | 220 Ω resistor |
| 1 | LED (any colour) |
| 1 | Breadboard |
| 6 | Jumper wires |

## Wiring diagram

![Wiring diagram](wiring-diagram.svg)

| From | To |
|------|----|
| Arduino 5V | Breadboard + rail |
| Breadboard + rail | One leg of the LDR |
| Other LDR leg | Junction point (also goes to A0 and to the 10 kΩ resistor) |
| Junction point | Arduino A0 |
| 10 kΩ resistor (other end) | Breadboard − rail |
| Arduino D2 | 220 Ω resistor |
| 220 Ω resistor (other end) | LED long leg (+) |
| LED short leg (−) | Breadboard − rail |
| Arduino GND | Breadboard − rail |

The LDR and the 10 kΩ resistor form a voltage divider. In bright light the LDR's resistance drops, so the voltage at A0 rises. In the dark it falls.

## How to run

**On an Arduino Uno**

1. Build the circuit above.
2. Open `ldr_led/ldr_led.ino` in the Arduino IDE.
3. Select **Tools → Board → Arduino Uno** and the correct port.
4. Click **Upload**.
5. Open **Tools → Serial Monitor** at **9600 baud** to see the readings.

**In Tinkercad Circuits**

1. Build the same circuit.
2. Click **Code**, switch to **Text**, and paste the contents of `ldr_led/ldr_led.ino`.
3. Click **Start Simulation**, then click the LDR and drag its light slider to change brightness.

## Expected behaviour

| Light level | Reading on A0 | LED |
|-------------|---------------|-----|
| Dark | below 450 | ON |
| Bright | above 550 | OFF |
| In between | 450 – 550 | stays in its previous state |

## Design decisions

- **200 ms read interval.** Light changes slowly, so five readings a second is responsive without flooding the Serial Monitor.
- **Non-blocking timing with `millis()`** instead of `delay()`, so the program is not frozen between readings and is easy to extend later.
- **Two thresholds (hysteresis).** A single threshold makes the LED flicker when the light sits near the switching point. Using 450 and 550 gives a stable dead band.
- **220 Ω LED resistor.** Limits the LED current to roughly 14 mA with a typical red LED, which is safe for the LED and the Arduino pin.
- **10 kΩ divider resistor.** A common value that gives a usable reading range with typical LDRs.

## Tuning and troubleshooting

- **LED switches at the wrong brightness:** open the Serial Monitor, note the readings in your lighting, and change `DARK_BELOW` and `BRIGHT_ABOVE` in the sketch.
- **LED does the opposite of what is expected:** the LDR and 10 kΩ resistor are swapped. Swap them back, or reverse the comparisons in the code.
- **LED never lights:** check the LED direction (long leg towards the resistor and D2) and that its short leg reaches the − rail.
- **Readings stuck at 0 or 1023:** check that the junction is wired to A0 and that the 10 kΩ resistor reaches GND.

## Repository layout

```
.
├── README.md
├── wiring-diagram.svg
└── ldr_led/
    └── ldr_led.ino
```
