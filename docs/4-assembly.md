# 4. Putting it together

"Left" and "right" are always as seen from the **front** of the clock. All screws are M3 × 8, except the two M3 × 10 in the lead clamp. Tighten them gently: they cut their own thread in the plastic.

## Set the sensors on the table first

They are very hard to adjust once a drum is on.

1. Load the software ([step 3](3-setup.md)), then connect one sensor to the board: **+** to 3V3, **G** to GND, **D0** to pin 12.
2. Find the magnet's **north** side. Hold one face about 3 mm from the flat, marked side of the small black sensor. Turn the trimmer until the module's second light changes as the magnet comes close and changes back when it leaves. If you can't get that, flip the magnet and try again.
3. The side that works is the one that must face the sensor. **Mark it with a pen.**
4. Set the other two sensors with the same side. Digit 1 Magnet in Home Assistant should follow the light.

## Build a digit (three times)

![One digit from the side](images/digit.png)

1. **Magnet.** Press it into the drum end marked **N**, with the marked side facing **out**. Check it against a sensor, then glue it. If it's the wrong way up, push it out through the small hole at the back.
2. **Wheel.** Push it into the other end of the drum until it snaps and seats.

### Load the flaps

![The cap, with its arrow and gate](images/cap.png)

3. Stand the drum on its N end and put the cap on top. The notch in the drum's rim marks the first hole.
4. Going **clockwise** as you look down on the cap, load: blank, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, book. Then the same twelve again. The side with the **top half** of a flap's own number faces the flap loaded before it.
5. For each flap, lift the cap slightly and turn its arrow to the slot. Put the left pin in its hole, then swing the right pin in through the gate.
6. When all 24 are in, turn the cap until its ribs drop into the notches. Turn the drum by hand: every flap should swing freely.

### Fit it in its frame

7. Put the motor on the **outside** of the frame's left wall, with its shaft through the hole. Use two screws from inside and two nuts outside.
8. Zip-tie the sensor to the same wall, with its marked side facing the drum.
9. Slide the drum in from the right, N end first, onto the motor shaft. The flat sides must line up. Don't force it.
10. Fit the lid on the right, with its pin in the middle of the cap. Use three screws.

**Now test this digit on the table.** Wire it as digit 1 ([wiring](5-wiring.md)), and check that it finds home and shows the right numbers before you build the next one.

## Build the case

11. Screw the four legs on from inside, leaning outward, with each pocket over its small tooth. Stick on the rubber feet and glue on the knob.
12. Fit the face from the front. Its four screws go in from the back, down the guide tubes. Use the long driver, with a bit of putty to hold each screw.
13. Slide each digit in from the back, raised about 2 mm to clear the edge, then lower it. Fix each one with two screws into the face.

## Fit the back

14. On the inside of the back, zip-tie the three motor boards, the ESP32 (USB end **down**, pins facing you) and the four lever connectors (wire holes **down**).
15. Pass the power lead through the round hole. Clamp it with the two M3 × 10 screws, then put a tight zip tie round it through the small tunnel above.
16. **Tug the lead hard.** It must not move.
17. Do the [wiring](5-wiring.md).
18. Loop the spare wire over the hooks, away from the ESP32's top end, where its aerial is. Close the back and fit its four screws.

## On the shelf

**Fix the cable to the shelf with the cable clip, leaving a little slack at the clock.** In a simulation, the clock on its rubber feet stayed put with a 7 N pull on the cable (about 700 g) and tipped at 9 N.

If one digit ever breaks, take off the back and undo that digit's two screws. It slides out on its own.
