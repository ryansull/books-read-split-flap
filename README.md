# Books-read split-flap counter

A 3D-printed, retro clock that flips to the number of **books read this year**. The number comes from a helper in Home Assistant.

![The clock from the front and side](docs/images/front.png)

- **Three digits**, 0 to 999, with 24 real flaps each. Leading zeros stay blank.
- **Finds its own place.** A magnet on each drum lets it correct itself every time the number changes.
- **No soldering.** Everything plugs or clamps together.
- About 245 mm wide, 106 mm deep and 145 mm tall with its legs.

> **Status:** designed and checked on a computer. It has not been printed or run on real parts yet, so print and test in the order given.

## Make one

1. [Parts, tools and filament](docs/1-parts.md)
2. [Printing](docs/2-printing.md)
3. [Setting up the board and Home Assistant](docs/3-setup.md)
4. [Step-by-step assembly](docs/4-assembly.md), with a picture for each of the 37 steps ([PDF](docs/assembly-guide.pdf))
5. [Wiring diagrams and checklists](docs/5-wiring.md)
6. [Calibrating, and fixing problems](docs/6-calibration.md)

## What's in here

| Folder | Contents |
|---|---|
| `cad/print` | Print files, numbered by plate. [Printing](docs/2-printing.md) has the order |
| `cad/source` | The editable design, for the Partdown CAD tool in Claude's 3D Builds |
| `firmware` | ESPHome settings, the drum code and its tests |
| `docs` | The guides above |

Run the drum tests with `g++ -std=c++17 -o test_core firmware/tests/test_core.cpp && ./test_core`.

## Credit

The working principle follows [scottbez1/splitflap](https://github.com/scottbez1/splitflap) (Apache-2.0). The geometry and code here are original. The build was inspired by [this video](https://youtu.be/ZLpb2nlNNAM).
