# IR Object / Smoke Detection Alarm (Arduino Nano)

A simple detection system built on an **Arduino Nano**. An **IR LED (TX)** sends out infrared light and an **IR photodiode (RX)** measures how much comes back. When an object (or smoke) reflects or blocks the light, the reading on the analog pin changes and a **buzzer** sounds.

## How it works

```
   TX (IR LED)                        RX (IR photodiode)

      |\  |                               |/  |
  ----| \ |----   ))) IR light )))   ----|<  |----
      | / |                               |\  |
      |/  |                               |
```

1. The TX IR LED continuously sends out infrared light.
2. The RX photodiode picks up the IR light and its resistor divider produces a voltage on **A5**.
3. The Arduino reads A5 (0-1023) and averages 10 readings to reduce noise.
4. When the value **drops below the threshold**, the alarm turns on and the buzzer sounds.
5. The alarm turns off again once the value rises above the threshold plus a small margin (hysteresis), so it doesn't flicker.

## Components

| Qty | Part | Notes |
|---|---|---|
| 1 | Arduino Nano | |
| 1 | IR LED (TX) | Clear 5 mm LED |
| 1 | IR photodiode (RX) | Black 5 mm photodiode |
| 1 | Passive buzzer | Needs `tone()` |
| 1 | NPN transistor | Switches the buzzer (BC547 / 2N2222 / 2N3904) |
| 1 | 10 kΩ resistor | RX pull-up |
| 2 | 200 Ω resistors | Made from 2 × 100 Ω in series each |
| 2 | 3.7 V Li-ion cells | In series for 7.4 V (optional, for battery power) |
| 1 | Switch | Optional, for the battery |
| - | Breadboard and jumper wires | |

## Wiring

| From | To |
|---|---|
| TX (IR LED) long leg (+) | 200 Ω resistor, then **5V** |
| TX (IR LED) short leg (−) | **GND** |
| RX (photodiode) short leg | 10 kΩ resistor, then **5V**, and the same point goes to **A5** |
| RX (photodiode) long leg | **GND** |
| **D8** | 200 Ω resistor, then transistor **base** |
| Transistor **emitter** | **GND** |
| Transistor **collector** | Buzzer **(−)** |
| Buzzer **(+)** | **5V** |

> **Check your transistor's pinout.** The order of collector, base and emitter differs between models (for example BC547 is C-B-E, while 2N3904 is E-B-C seen from the flat side).

### Battery power (optional)

- Put the two 3.7 V cells **in series** (Battery 1 (+) to Battery 2 (−)) to get 7.4 V.
- Battery 1 **(−)** goes to Nano **GND**.
- Battery 2 **(+)** goes through a switch to Nano **VIN**.
- **Never connect the batteries to the 5V pin.**

## Setup and calibration

1. Open `smoke_detector.ino` in the Arduino IDE.
2. Select **Board: Arduino Nano** and the correct COM port.
3. Upload the code and open the Serial Monitor at **9600 baud**.
4. Note the value with **nothing** in front of the sensor, then with your hand or a white paper **2-5 cm** in front.
5. Set `detectionThreshold` halfway between those two numbers and upload again.

If the reading goes **up** instead of down on detection, change the `<` check in the code to `>` (and flip the hysteresis logic).

## Pin summary

| Pin | Function |
|---|---|
| A5 | RX analog input |
| D8 | Buzzer control (through the transistor) |
| 5V / GND | Power for the sensors and buzzer |
| VIN | Battery input (7-12 V) |

## Troubleshooting

| Problem | Fix |
|---|---|
| Value always about 1023 | RX resistor is too small (use 10 kΩ or higher), RX legs are reversed, or the TX isn't lit. |
| Value always 0 | Check that A5 is connected to the RX/10 kΩ junction and not directly to GND. |
| Buzzer only clicks | It is a passive buzzer, so it must be driven with `tone()` (already used in the code). |
| Buzzer silent | Check the transistor pinout and that the buzzer (+) is on 5V. |
| TX not visible on a phone camera | Try the front camera, or flip the TX legs. Test by pointing the TX straight into the RX. |

## Notes

- The sensor detects **nearby objects** (a few cm) and can be affected by sunlight or bright lamps. Test it indoors.
- A true smoke detector would use a gas/smoke sensor such as the **MQ-2**. The rest of this circuit and code would stay almost the same.

## Files

- `smoke_detector.ino`: Arduino code
- `README.md`: this file
