# Build Guide

## Parts list
- 1x Arduino pro micro
- 13x 4 pin 6x6x3.2mm push buttons
- adhesive backed copper tape
- 2x M2 4x3.2mm brass headed insert
- 2x M2*12 bolts

## Print list
- 1x [Case top](./case-design/case-top.stl)
- 1x [Case bottom](./case-design/case-bottom.stl)
- 1x [Button](./case-design/buttons.stl)
- 1x [PCB](./pcb-design/nokia-keeb_v2.stl)
> Alternatively you can use the provided [3mf file](./case-design/case-top.stl)
> to print the case and buttons with legends

## Steps
### Build the keyboard
1) Print out all the parts from the parts list.
2) Cover the raised side of the PCB with copper tape.

![copper tape](./assets/build/pcb-copper-tape.jpg)

3) Cut around the traces with a sharp knife.

![copper cut](./assets/build/pcb-copper-cut.jpg)

4) Remove the excess coper tape from around the traces.

![copper removed](./assets/build/pcb-traces.jpg)

5) Insert the buttons into the back side of the PCB.

![insert buttons](./assets/build/pcb-insert-buttons.jpg)

6) Solder the buttons to the PCB.
    - This is a little more difficult than soldering to a proper milled PCB
      but still fairly easy

![solder buttons](./assets/build/pcb-traces-solder.jpg)

7) take the pin strips that come with the arduino pro micro and push the plastic
separator to the bottom of the pins, then push them through from the back side 
of the PCB.

![insert pins](./assets/build/pcb-insert-pin-headers.jpg)

8) Solder the pins in place.
    - At this point if you have one it is worth using a multimeter to probe the
      connections between the buttons and final pins.
      At least one of the top two legs of each button should connect to ground.
      At least one of the bottom two pins should connect to one of the data
      pins and not connect to ground unless the button is pressed.

![solder pins](./assets/build/pcb-pin-header-solder.jpg)

9) Use a soldering iron to insert the heated inserts into the top case.

![heated inserts](./assets/build/case-top-insert-2.jpg)

10) Insert the buttons into the top case.

![insert buttons](./assets/build/case-top-buttons.jpg)

11) feed the USB-C connector through the cut out in the bottom case.

![usbc insert](./assets/build/case-bootom-insert-pcb.jpg)

12) Carefully put the bottom case on top of the top case and screw in the two
bolts.

![screw in bolts](./assets/build/case-bottom-bolts.jpg)

13) Admire your handy work.

![final with legends](./assets/build/final_legends.jpg)

### Flash the firmware
1) Plug the keyboard into your computer
2) Open the [Arduino Sketch](./nokia-keyboard.ino) in the Arduino IDE.
3) Update any build settings you require
  - `TIMEOUT`: time after last press before the key's character cycle is locked in
  - `IMMEDIATE_FEEDBACK_TIMEOUT`: Amount of time to hold the mode select button to toggle immediate mode
  - `IMMEDIATE_FEEDBACK_DEFAULT`: If the board boots with immediate mode enabled or not
3) Select the correct board `Tools -> Board -> Arduino AVR Boards -> Arduino Leonardo`
4) Select the device `Tools -> Port -> /dev/tty/ACM0` 
    - In windows I believe this will be something like `COM1`
5) Compile the sketch `Ctrl+R`
6) Upload the sketch to the board `Ctrl+U`
7) You are done

