# 2. Printing

![All eleven plates](images/plates.png)

The files are in `cad/print`, numbered in the order to print them. They fit a 256 × 256 mm bed with a 0.4 mm nozzle.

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
| `01-fit-test` | 3 (flaps 2) | 20–40% (flaps 100%) | 36 |
| `02`, `03`, `04-flaps` | 2 | 100% | 39 to 44 each |
| `05-frames-and-lids` | 3 | 20–30% | 177 |
| `06-drums-wheels-caps` | 3 | 40% (wheels 100%) | 42 |
| `07-face` | 3 | 30% | 50 |
| `08-case` | 4 | 15% | 320 |
| `09-back-and-lead-clamp` | 3 | 20% (clamp 100%) | 82 |
| `10-knob` | 3 | 30% | 2 |
| `11-legs` | 4 | 100% | 11 |

**Don't re-arrange the plates.** The case and back are turned 45° to fit, and the flaps leave room for the prime tower.

## Print the fit test first

![The fit-test pieces](images/fit.png)

Do these checks before printing anything else. Tell me what you find, and I can change the sizes.

- [ ] **Shaft gauge:** push each labelled hole onto a motor shaft. You want the smallest one that goes on with firm finger pressure and doesn't rock.
- [ ] **Drum:** it should slide onto the shaft the same way, all the way to its stop.
- [ ] **Wheel:** it should snap into the open end of the drum and stay there.
- [ ] **Flaps:** load the four flaps ([how](4-assembly.md#load-the-flaps)). Hold the drum sideways and turn it slowly. Each flap must swing and drop by its own weight.
- [ ] **Wall piece:** a real motor and a real sensor board should both sit in their places without touching.
- [ ] **Magnet:** it should press into its pocket by hand.
- [ ] **Colours:** the cream numbers should look clean and bright, with no dark showing through.

Then print one digit's flaps (`02`), `05` and `06`, and **get one digit working** before printing the rest.
