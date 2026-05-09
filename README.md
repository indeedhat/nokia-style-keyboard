# Nokia style keyboard
This keyboard was designed as an accessibility device for a friend who cannot
use a standard keyboard because of physical disability and wanted a better option
than the on screen keyboard.

## Key map
characters are in press order
| key | characters | Notes |
| --- | ---        | ---   |
| 1   | . , ? ! \ " ( ) @ / : _ - + & % * = < > $ | |
| 2   | a b c | |
| 3   | d e f | |
| 4   | g h i | |
| 5   | j k l | |
| 6   | m n o | |
| 7   | p q r s | |
| 8   | t u v | |
| 9   | w x y z | |
| 0   | " " | Its just the space bar|
| *   | N/A | This is the backspace key |
| #   | N/A | This key toggles between typing model (Lower Case, Upper Case, Numbers)<br />Press and hold to toggle [Immediate Feedback Mode](#immediate-mode) |
| Enter  | N/A  | This is the enter key |

## Button layout
![Layout](assets/layout.png)

## Immediate Mode
Immediate mode is designed to give you immediate visual feedback as you type,
the type symbol will change in real time as you cycle through the symbols for
the key.

When enabled you will see the current letter state for you button press
for example when you press 2 twice it will first type an "a" then 
replace it with a "b" in real time

When disabled you will get no feedback until the key timeout is reached and
the final character is actually typed

## "Gaming" Mode
in this mode it behaves like a normal keyboard (just one with very few keys).
Pressing a key down triggers the keydown event, and letting go triggers the keyup event.
Keymap:
| | | |
| --- | --- | --- |
| Q | W | E |
| A | S | D |
| Z | X | C |
| Ctrl | Shift | Mode Switch |
|  | Space |  |

## Build Guide
Full build instructions along with example images can be found [here](./build-guide.md)
