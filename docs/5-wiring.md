# 5. Wiring

Use this page with steps 7 to 10 and 24 of the [assembly guide](4-assembly.md). **Keep the charger unplugged while you wire.** Do one row at a time and tick it off.

The diagrams show the inside of the back, the way you'll see it, but simplified. **Go by the names printed on your own boards**, because the order of the pins can differ.

Use the same colours all the way through, for example **red** for 5 V, **orange** for 3.3 V, **black** for GND.

**Wires into lever connectors:** lift the lever, push the pin in until its plastic end touches, close the lever, then **tug it**. If it comes out, do it again.

## Power, on the back

![Power wiring](images/wire-1-power.png)

| ✓ | From | To | Wire |
|---|---|---|---|
| ☐ | GND connector (left) | GND connector (right) | male to male |
| ☐ | Motor board 1 **−** | GND (left) | male to female |
| ☐ | ESP32 **GND** | GND (left) | male to female |
| ☐ | Motor board 2 **−** | GND (right) | male to female |
| ☐ | Motor board 3 **−** | GND (right) | male to female |
| ☐ | Motor board 1 **+** | 5V | male to female |
| ☐ | Motor board 2 **+** | 5V | male to female |
| ☐ | Motor board 3 **+** | 5V | male to female |
| ☐ | ESP32 **5V** | 5V | male to female |
| ☐ | ESP32 **3V3** | 3.3V | male to female |

Leave the small **jumper cap** on each motor board next to its power pins. Without it, the motor gets no power.

## Motor signals, on the back

![Motor signal wiring](images/wire-2-signals.png)

All female to female.

| ✓ | Motor board | IN1 | IN2 | IN3 | IN4 |
|---|---|---|---|---|---|
| ☐ | Digit 1 | 1 | 2 | 3 | 4 |
| ☐ | Digit 2 | 5 | 6 | 7 | 8 |
| ☐ | Digit 3 | 9 | 10 | 11 | **TX** |

The numbers are the ones printed on the ESP32. Once it is mounted, its names face the back panel, so use the diagram. Its **5V** and **TX** corners must sit beside the same words on the panel.

## Between the back and the clock

![Sensor wiring](images/wire-3-sensors.png)

Lean the back in its **two stands**, right behind the clock. Don't lay it flat: some sensor wires are too short for that.

| ✓ | Sensor | **D0** (female to female) | **G** (male to female) | **+** (male to female) |
|---|---|---|---|---|
| ☐ | Digit 1 | ESP32 pin **12** | GND (left) | 3.3V |
| ☐ | Digit 2 | ESP32 pin **13** | GND (left) | 3.3V |
| ☐ | Digit 3 | ESP32 pin **RX** | GND (right) | 3.3V |

Leave each sensor's **A0** pin empty. **Never connect a sensor to 5 V**: it would put 5 V on the ESP32's pin.

☐ Plug each motor's white connector into its own board.

## The power lead

☐ **Red** to 5V, **black** to GND (right). **Swapping these would overheat the motors and boards.** Check which is which with a meter first, even if the wires are red and black.

## Before you plug it in

- [ ] With all three digits connected: both GND connectors are full, 5V is full, and 3.3V has one empty hole
- [ ] No bare metal shows at any connector
- [ ] Nothing from 5V goes to a sensor or to the ESP32's 3V3 pin
- [ ] Every wire passes a gentle tug
- [ ] The USB cable is **not** connected
- [ ] Someone who knows electronics has looked it over

Plug in the charger. All three drums should turn within a few seconds, then stop. **If anything smells, smokes or gets too hot to touch, unplug it at once.**
