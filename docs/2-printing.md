# 2. Printing

![All twelve plates](images/plates.png)

The files are in `cad/print`, numbered by plate. They fit a 256 × 256 mm bed with a 0.4 mm nozzle.

## Opening a file

1. Open it in Bambu Studio. It will say the file isn't from Bambu Lab, which is expected.
2. **Match the colours.** Each part should go to the filament of its own colour. Check the picture on screen before you slice: dark flaps with cream numbers, cream face with gold trim.
3. Check these settings, because Bambu Studio may not take them from the file:

| Setting | Value |
|---|---|
| Layer height, including the first layer | **0.2 mm** |
| Supports | **Off**, on every plate |
| Brim, for the case, back and legs | 5 mm, outer only |
| Prime tower, for plates with two or more colours | On. There is room on the left |
| Walls and infill | As in the table below |

| File | Walls | Infill | Grams |
|---|---|---|---|
| `01-fit-test` | 3 (flaps 2) | 20–40% (flaps 100%) | 35 |
| `01b-helpers` | 3 | 20% | 68 |
| `02`, `03`, `04-flaps` | 2 | 100% | 44 each |
| `05-frames-and-lids` | 3 | 20–30% | 168 |
| `06-drums-wheels-caps` | 3 | 40% (wheels 100%) | 37 |
| `07-face` | 3 | 30% | 47 |
| `08-case` | 4 | 15% | 321 |
| `09-back-and-lead-clamp` | 3 | 20% (clamp 100%) | 74 |
| `10-knob` | 3 | 30% | 2 |
| `11-legs` | 4 | 100% | 11 |

**Don't re-arrange the plates.** The case and back are turned 45° to fit, and the flaps leave room for the prime tower.

## Print the fit test first

![The fit-test pieces](images/steps/01-fit-test.jpg)

Do these checks before printing anything else. Tell me what you find, and I can change the sizes.

- [ ] **Shaft gauge:** push each labelled hole onto a motor shaft. You want the smallest one that goes on with firm finger pressure and doesn't rock.
- [ ] **Drum:** it should slide onto the shaft the same way, all the way to its stop.
- [ ] **Wheel:** it should snap into the open end of the drum and stay there.
- [ ] **Flaps:** load the four flaps ([how](4-assembly.md), step 17). Hold the drum sideways and turn it slowly. Each flap must swing and drop by its own weight.
- [ ] **Wall piece:** lay a real sensor board in the slanted slot, then a real motor over it. Both should sit flat. Look at the underside of the slot too: it should be clean, with no droopy strands.
- [ ] **Motor boards, lever connectors and ESP32:** measure yours against the sizes in the [parts list](1-parts.md).
- [ ] **Magnet:** it should press into its pocket by hand.
- [ ] **Colours:** the cream numbers should look clean and bright, with no dark showing through.

## Then print in this order

1. **One digit and its test bench:** `01b`, `02`, `05`, `06` and `09`. The back (`09`) comes early because it runs the first digit's test. **Get one digit working** before you go on.
2. **The rest:** `03`, `04`, `07`, `08`, `10` and `11`.

`01b-helpers` is a drum stand, a side prop, two leaning stands for the back, and four pads. They aren't part of the clock, but the guide uses them, and you'll want them again for repairs.
