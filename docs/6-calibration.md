# 6. Calibrating, and fixing problems

## Line up the numbers

Each drum finds its magnet, then turns a set number of steps to its first flap. You set those steps once per digit.

With only one digit connected, use **800** instead of 888, and ignore **Fault**: it stays on until all three are connected.

1. Set **Books Read** to **888** in Home Assistant and wait for the drums to stop.
2. On the **Books Counter** device, change **Digit 1 Offset**:

| You see | Do this |
|---|---|
| A lower number, such as 7 | Add **170** for each number it's behind |
| A higher number, such as 9 | Take away **170** for each number it's ahead. At 0 or below, add 2038 |
| The right number, but the flap hasn't quite dropped | Add 20 at a time |
| The right number, but the next flap is about to go | Take away 20 at a time |

3. Do the same for digits 2 and 3.
4. Try 7, 42, 105 and 999. Press **Re-home** and check that each comes back right.

Lowering an offset turns the drum about half a turn, because it goes round to its other copy of the number. That's normal. Your settings are saved within a few seconds.

## Problems

| What happens | Try |
|---|---|
| **Fault** is on and a drum has stopped | It didn't see its magnet. Watch **Digit Magnet** while pressing **Re-home**. Check that sensor's three wires, then its trimmer, then which way round the magnet is. A new number or **Re-home** tries again |
| A motor buzzes but doesn't turn | Two of its IN wires are swapped. Check them against the table |
| A motor does nothing | Check the jumper cap and the + and − wires on its board |
| A drum turns the wrong way | Add `reverse: true` to that digit in the settings file |
| A digit is always wrong by the same amount | Change its offset |
| A digit is wrong now and then | A flap is catching or the drum slips on the shaft. Press **Test** and watch every flap drop |
| Two flaps fall together, or one sticks | Look for strings or blobs on its pins and in its slot |
| It shows a book on every digit | It's waiting for its first number. Check WiFi, and that the helper has a number |

**Every new number makes all three drums turn once,** about 7 to 10 seconds. That's how it checks itself. To move only the flaps that change, add `check_on_change: false` under `split_flap:`. A knocked drum could then stay wrong for months.
