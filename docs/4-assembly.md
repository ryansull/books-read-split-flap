# 4. Step-by-step assembly

There is also a [printable PDF](assembly-guide.pdf), which adds the software and calibration pages, and the same steps in 3D in the **Build it** tab of the design.

- "Left" and "right" are always as seen from the **front** of the clock.
- Every screw is **M3 × 8**, except the two **M3 × 10** in the lead clamp. They cut their own thread, so stop when they are snug.
- If some plates aren't printed yet, do step 2 for those parts later. Just do it before you put them together.

**Safety**

- **Keep the charger unplugged** except where a step says to plug it in.
- **Never have USB and the charger connected together.** It can damage the board or your computer.
- **Keep the small magnets away from children and pets.** Swallowing two or more is an emergency.
- If anything smells, smokes or gets too hot to touch, unplug it at once.
- Have someone who knows electronics look over the wiring before its first power-up.

## Before you start

### 1. Try the fit test before printing more

![Try the fit test before printing more](images/steps/01-fit-test.jpg)

- The fit test plate has a spare drum, four flaps and two gauges.
- Motor shaft: push it into each hole of the small gauge. The middle hole should slide on snugly by hand.
- Wall piece: lay a sensor board in its slot, then lay the motor over it. Both should sit flat.
- Spare drum: the four flaps should swing freely.

> **Check before you go on:** Note which gauge hole fits best and anything that is too tight or loose. The sizes can be changed before you print the other plates.

### 2. Run a screw in and out of the deep holes

![Run a screw in and out of the deep holes](images/steps/02-run-screws.jpg)

- The screws cut their own thread. The first time is the stiffest, so do it while the parts are open in front of you.
- Use one M3 × 8 and the long 2 mm driver. Turn it in straight until it is nearly home, then take it out.
- Do 20 holes: 10 in the back of the face, 4 in the corner posts of the case, 1 in each leg and 2 in the clamp block on the back.
- Stop when it gets snug. Forcing it strips the plastic.

## Part A: the back, with all its wiring

You need plate 09, and the software already on the ESP32 ([how](3-setup.md)).

### 3. Tie the four lever connectors to the back

![Tie the four lever connectors to the back](images/steps/03-back-levers.jpg)

- Lay the back flat with its printed words up.
- Put a lever connector in each of the four pockets along the top. Levers face you, wire holes face the bottom edge.
- Hold each one with a small zip tie through the slots beside it. The tie lies in the groove on the outside. Cut off the tail.

### 4. Tie in the three motor boards

![Tie in the three motor boards](images/steps/04-back-motor-boards.jpg)

- Turn each board so that its printed words read the right way up: the IN1 to IN4 pins on the left, the + and - pins at the bottom.
- Set it between its corner posts. Pass a zip tie across the lower end of the black chip, just below the white socket.
- Leave the small jumper cap beside the + and - pins where it is. Without it the motor gets no power.

> **Check before you go on:** Nothing covers the white socket or any pin.

### 5. Tie in the ESP32

![Tie in the ESP32](images/steps/05-back-esp32.jpg)

- Load the software onto it first, over USB, as the setup page says. Then take the USB cable off.
- Pins face you, and the USB socket points to the bottom edge.
- The corner with the 5V pin goes beside the printed 5V. The corner with the TX pin goes beside the printed TX.
- Hold it with a zip tie down the middle, between the two rows of pins.

> **Check before you go on:** Upside down would put power on the wrong pins.

### 6. Clamp the power lead

![Clamp the power lead](images/steps/06-back-lead.jpg)

- The charger stays unplugged until a step says to plug it in.
- Push the bare end of the lead through the round hole from outside. Pull through about 15 cm.
- Lay it in the groove, put the clamp over it, and drive in the two M3 × 10 screws.
- Put a zip tie round the lead and through the small tunnel above the clamp. Pull it tight.

> **Check before you go on:** Tug the lead hard from outside. It must not move.

### 7. Wire the power on the back

![Wire the power on the back](images/steps/07-back-power-wires.jpg)

- Use red for 5 V, black for GND and orange for 3.3 V.
- Black: link the two GND connectors. Left GND takes motor board 1 - and ESP32 GND. Right GND takes motor boards 2 - and 3 -.
- Red: 5V takes the + of all three motor boards, and the ESP32 pin 5V.
- Orange: 3.3V takes the ESP32 pin 3V3.
- To connect a wire: lift the lever, push the pin in up to its plastic end, close the lever, then tug the wire. If it comes out, do it again.
- If you see anything from 5V going to a sensor or to the 3V3 pin, stop and move it. That would break the board.

![Wiring diagram](images/wire-1-power.png)

### 8. Wire the motor signals on the back

![Wire the motor signals on the back](images/steps/08-back-signal-wires.jpg)

- Twelve female to female wires, from the ESP32 to the IN pins.
- Motor board 1: pins 1, 2, 3, 4 to IN1, IN2, IN3, IN4.
- Motor board 2: pins 5, 6, 7, 8 to IN1, IN2, IN3, IN4.
- Motor board 3: pins 9, 10, 11, TX to IN1, IN2, IN3, IN4.
- The pin names are on the hidden side of the ESP32, so count from the printed 5V and TX corners with the pin map.

![Wiring diagram](images/wire-2-signals.png)

### 9. Connect the power lead, red and black

![Connect the power lead, red and black](images/steps/09-back-lead-wires.jpg)

- Swapped wires would overheat the motors and boards, so check which is which, even if they are red and black. Plug the lead into the charger with the bare ends held apart, and touch a meter to them: about +5 V means that the red probe is on plus. Then unplug it.
- Plus goes to 5V. Minus goes to the right GND.
- No meter? Ask someone who has one.

> **Check before you go on:** No bare metal shows at any connector, every wire passes a tug, and someone who knows electronics has looked it over.

### 10. Lean the back in its two stands

![Lean the back in its two stands](images/steps/10-back-on-stands.jpg)

- Set the two leaning stands about 14 cm apart, with their low ends toward you.
- Drop the bottom edge of the back into the slots, words facing you.
- It leans like a cookbook, so you can see and reach every connector.

## Part B: one digit

You need plates 01b, 02, 05 and 06. **Build and test one digit completely before you start the other two.**

### 11. Lay a sensor in the frame

![Lay a sensor in the frame](images/steps/11-sensor.jpg)

- The sensor goes on before the motor, because the motor covers its tip.
- Lay the frame with the slotted wall up. Lay the board in the slanted slot: the fork with the small black sensor toward the big round hole, the pins toward the edge.
- The blue trimmer faces up. The flat marked face of the small black sensor faces down into the frame.
- Press the black sensor gently down until it touches the floor of its pocket, about 3 mm. Its legs bend. A bit of tape over it helps to keep it there.
- Hold the board with two zip ties, 2.5 mm wide, through the slots on each side. Put their square heads on the outside, and cut off the tails.

> **Check before you go on:** Look inside. Nothing sticks out past the wall.

### 12. Screw the motor over the sensor

![Screw the motor over the sensor](images/steps/12-motor.jpg)

- Lay the motor on the same side, with its shaft through the big hole. Turn it so that its two ears cover the two holes and the blue box points away from the sensor.
- Push two M3 × 8 screws through from inside the frame. Put a nut on each, behind the motor ears, and hold it with a finger while you tighten.

> **Check before you go on:** The motor lies flat and does not rock on the sensor.

### 13. Push three wires onto the sensor

![Push three wires onto the sensor](images/steps/13-sensor-wires.jpg)

- The names are printed on the sensor board: A0, G, + and D0. Go by the names, because the order can differ between boards.
- Orange on +: male to female wire.
- Black on G: male to female wire.
- Yellow on D0: female to female wire.
- Leave A0 empty. These three wires stay on from now on.

### 14. Find the right side of the magnet

![Find the right side of the magnet](images/steps/14-magnet-test.jpg)

- Small magnets are dangerous if swallowed. Two or more can pinch the gut together and need emergency care, so keep them away from children and pets.
- Put a magnet in the small round pocket at the M end of the empty drum. Cover it with one layer of thin tape.
- Stand the frame upright and push the drum, M end first, all the way onto the motor shaft. Turn it until the flats line up.
- Plug this digit into the leaning back as digit 1: orange to 3.3V, black to the left GND, yellow to ESP32 pin 12, and the white motor plug into motor board 1.
- Plug in the charger. The drum should turn until it finds the magnet, then stop. Press Re-home in Home Assistant to turn it again. The second light on the sensor changes each time the magnet passes.
- If it makes one and a half turns and gives up, turn the blue trimmer a little and press Re-home. Still nothing? Unplug the charger, turn the magnet over and try again.
- Fault stays on in Home Assistant until all three digits are connected. That is normal.

### 15. Glue the magnet in

![Glue the magnet in](images/steps/15-magnet-glue.jpg)

- Unplug the charger. Pull the drum straight off the shaft.
- Mark the side of the magnet that faced out. Push it out through the small hole behind it, put a small drop of glue in the pocket, and press it back with the mark facing out. Wipe off any extra glue.
- Let the glue set fully, as its label says.

> **Check before you go on:** The magnet is level with the plastic or just below it.

### 16. Snap the wheel into the drum

![Snap the wheel into the drum](images/steps/16-wheel.jpg)

- The wheel goes in the other end of the drum, the one without the M. Its three fingers point into the drum.
- Turn it until the fingers meet the three windows, then push until it clicks and sits flat.

### 17. Load the 24 flaps

![Load the 24 flaps](images/steps/17-load-flaps.jpg)

- Stand the drum on the drum stand, M end down. Its post stops the drum turning. Lay the cap on top.
- Start at the small notch in the rim of the drum. Go clockwise as you look down: blank, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, book. Then the same twelve again.
- For each flap: lift the cap a little and turn its arrow to the next slot. Put the lower pin in its hole, then swing the upper pin in through the gap in the cap.
- The side with the top half of the flap's own number faces the flap that went in before it.

> **Check before you go on:** Read the flaps round in order. Changing one later means taking the digit apart.

### 18. Lock the cap and try every flap

![Lock the cap and try every flap](images/steps/18-lock-cap.jpg)

- Turn the cap until its three ribs drop into the notches and it sits flat. The gap is now between two slots, so no flap can get out.
- Flick each flap. Every one should swing freely.
- Until the lid is on, only its weight holds the cap. Keep the drum upright.

### 19. Wrap the flaps round the drum

![Wrap the flaps round the drum](images/steps/19-wrap-flaps.jpg)

- Cut a strip of printer paper 25 mm wide and the full length of the sheet.
- Fold all the flaps the same way round, clockwise as you look down, so that each lies on the next like the pages of a closed fan.
- Wind the strip snugly round the middle and tape its end to itself. The bundle should be no wider than 80 mm.

> **Check before you go on:** Clockwise. The other way, the flaps jam in the frame.

### 20. Lay the frame on its side prop

![Lay the frame on its side prop](images/steps/20-frame-on-prop.jpg)

- Lay the frame on the side prop with the motor hanging down inside, and the open side up.
- The low lips of the prop sit round the edges of the frame. Let the wires come out at the back.
- The open front of the frame faces you.

### 21. Lower the drum into the frame

![Lower the drum into the frame](images/steps/21-drum-in.jpg)

- Lift the drum by its two ends with a finger on the cap. Lower it straight in, but about 7 mm off center, away from the bar that crosses the open front. It comes to rest on the motor shaft.
- Snip the paper strip and pull it out through the open front. Take care not to nick a flap.
- Slide the drum onto the shaft while you turn it slowly the other way, counterclockwise as you look down. If a flap catches on the bar, keep turning that way and never back.
- Keep turning gently until the drum drops about 5 mm. That is the flats of the shaft lining up. Never push hard.

### 22. Close the digit with its lid

![Close the digit with its lid](images/steps/22-lid.jpg)

- Lower the lid with its round pin into the middle of the cap. It should sit flat on the frame.
- Hold the frame with one hand. Put in the three M3 × 8 screws and tighten each a little at a time.
- Stand the digit up. Flaps drop into place.

> **Check before you go on:** Flick the top front flap. It should fall by itself.
- To get the drum out again, lay the digit on the prop, take the lid off and lift the drum straight up. The flaps need no strip for that.

### 23. Test this digit on the table

![Test this digit on the table](images/steps/23-digit-test.jpg)

- Stand the digit in front of the leaning back. Plug it in as digit 1, as you did for the magnet.
- Plug in the charger. It now shows the hundreds, and it stays blank below 100. So set the number in Home Assistant to 200, then 500, then 900, and check for 2, 5 and 9.
- If it stops a flap early or late, set Digit 1 Offset as the calibration page says.
- Unplug the charger before you touch any wire.

> **Check before you go on:** It is right ten times in a row.

### 24. Make two more digits the same way

![Make two more digits the same way](images/steps/24-digits-2-3.jpg)

- Repeat the steps from the sensor to the test. All three digits are the same.
- Now connect all three. Put a bit of tape marked 1, 2 or 3 on each. Set the number to 888 and set the three offsets. Each offset belongs to its place, so keep the digits in this order.
- Digit 2: yellow to pin 13, black to the left GND. Digit 3: yellow to pin RX, black to the right GND. Orange always goes to 3.3V.
- Then unplug the charger, and take the three digits off the back: the white plugs, and the far ends of the sensor wires. Leave the wires on the sensors.

![Wiring diagram](images/wire-3-sensors.png)

## Part C: the clock

You need plates 07, 08, 10 and 11, and three digits that work.

### 25. Screw the legs onto the case

![Screw the legs onto the case](images/steps/25-legs.jpg)

- The case has nothing in it yet, so there is room for your hand.
- Turn the case upside down on a soft cloth. Set a leg on it so that it leans outward, to the nearer end. The small tooth on the case fits its pocket.
- Hold the leg there. From inside the case, drive an M3 × 8 screw up into it with the short hex key. A bit of putty holds the screw on the key. Reach the front two through the front, and the rear two through the back.
- Do all four, then stick a rubber foot under each.

### 26. Glue on the knob

![Glue on the knob](images/steps/26-knob.jpg)

- It is only for looks. Put a little glue on its stem and push it into the hole on the right side, as seen from the front.

### 27. Lay the face down on four pads

![Lay the face down on four pads](images/steps/27-face-on-pads.jpg)

- Put a soft cloth on the table. Set out the four round printed pads in a row: one near each end of the face, and one on each side of the middle window.
- Lay the face on them, front down, with its windows clear of the pads.
- The pads hold the face just high enough to meet the screws.

### 28. Lower the case over the face

![Lower the case over the face](images/steps/28-face-in-case.jpg)

- Hold the case with its front edge down and its legs pointing the same way as the words on the face, which is the bottom.
- Lower it straight over the face until its edge rests on the cloth. The face slides up inside.
- Look down through the back: the four long guide tubes point at four holes in the face.

### 29. Screw the face in from behind

![Screw the face in from behind](images/steps/29-face-screws.jpg)

- Put a little putty on the tip of the long driver to hold an M3 × 8 screw.
- Lower it down a guide tube and turn it in. Do all four, then tighten each a little more. They pull the face up against its stops.
- Stand the clock up on its legs. Take the pads away.

> **Check before you go on:** Press each corner of the face. It should not move.

### 30. Slide the digits in from behind

![Slide the digits in from behind](images/steps/30-digits-in.jpg)

- Keep the clock standing on its legs, with its back toward you.
- Hold a digit upright with its window facing away from you. Let its wires trail out behind.
- Slide it in along its place, lifted about 1.5 mm, until it touches the face. Then lower it, so that the slot in its floor drops over the peg.
- From behind, digit 1 goes on the right, digit 2 in the middle and digit 3 on the left.

> **Check before you go on:** Pull each digit gently. It should stay on its peg.

### 31. Fix each digit with two screws

![Fix each digit with two screws](images/steps/31-digit-screws.jpg)

- Use the long driver, with putty to hold the screw.
- Each digit has two troughs along its roof. They guide the driver to two holes near the top of the face.
- Six M3 × 8 screws, two for each digit. Stop when they are snug.
- A dropped screw lands in the trough. Tip the clock back to get it out.

## Part D: joining it all up

### 32. Lean the back behind the clock and reconnect

![Lean the back behind the clock and reconnect](images/steps/32-reconnect.jpg)

- The charger is unplugged. Put the two stands behind the clock, low ends touching its rear feet. Set the back in them, words facing the clock.
- Stand at the front of the clock and look down over its top. You see the inside of the back the right way up.
- White motor plugs first: each into the motor board straight behind it.
- Orange, all three: 3.3V. Black, digits 1 and 2: left GND. Black, digit 3: right GND.
- Yellow: digit 1 to pin 12, digit 2 to pin 13, digit 3 to pin RX.
- Hold the top edge of the back while you push a pin in. Tug each wire.

> **Check before you go on:** No sensor wire goes to 5V.

### 33. Test it with the back still open

![Test it with the back still open](images/steps/33-last-test.jpg)

- Go through the list once more: + and - of the lead are right, every wire passes a tug, no bare metal shows, and USB is not connected.
- Use a charger with one single port, 5 V and 2.4 to 3 A, from a known brand. Never have USB and the charger connected together.
- Plug it in. All three drums should turn within a few seconds, then stop at the right number.
- If anything smells, smokes or gets too hot to touch, unplug it at once.
- Unplug the charger again.

### 34. Tuck the wires away

![Tuck the wires away](images/steps/34-dress-wires.jpg)

- Loop the spare length of the wires over the four hooks between the motor boards.
- Keep wires away from the top end of the ESP32, because its aerial is there.
- Keep them out of the gaps between the digits and the sides of the case.

### 35. Close the back

![Close the back](images/steps/35-close-back.jpg)

- Lift the back off its stands. Bring it up straight and push it on slowly, and feel for wires that get caught.
- Put in the four M3 × 8 screws, one in each corner.

> **Check before you go on:** The back sits flat all round. If it springs away, a wire is caught. Open it and look, and do not pull it shut with the screws.

### 36. Put it on the shelf

![Put it on the shelf](images/steps/36-on-the-shelf.jpg)

- Fix the lead to the shelf with the cable clip, and leave a little slack at the clock. Then a pull on the cable pulls the clip, not the clock.
- Plug in the charger.
- Set the number of books in Home Assistant.

### 37. If a flap or digit ever breaks

![If a flap or digit ever breaks](images/steps/37-repair.jpg)

- Unplug the charger. Take the four screws out of the back and lean it in its stands. Unplug only the digit that broke.
- Undo its two deep screws, lift it about 1.5 mm and slide it out.
- Lay it on the side prop and take off the lid. Lift the cap a little, turn its gap to the broken flap and swap that flap.
- Put it back in the same order, and test it before you close the back.
