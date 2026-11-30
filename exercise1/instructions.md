# Exercise Session 1

Work through the exercises in order. Write your answers directly in this file, in the
`_Answer:_` blocks under each question, and commit it together with any `.cpp` files
you are asked to attach, to your own copy of the repository.

---

## Exercise 1: Verify your setup

Confirm that the [`SETUP.md`](../SETUP.md)
instructions have been followed and your Pico development environment is in place.

**Anything that did not work, and how you solved it:**

> _Answer:_ The Raspberry Pi Pico development environment was set up using SETUP.md.
Visual Studio Code and the Raspberry Pi Pico extension were installed.
The Pico SDK and required build tools were configured.
> 
---

## Exercise 2: Build and run the blinker

Create, build and flash the example **Blink** project to confirm that your development
environment works from source code all the way to running firmware on the Pico W.

### Instructions

1. Open **Visual Studio Code**.
2. Open the **Raspberry Pi Pico** extension from the sidebar.
3. Create a new project and select the **Blink** example.
   - Select **Pico W** as the target board.
   - Choose a folder for the project.
   - Create/open the project in VS Code.
4. Add `stdio_init_all();` as the first step inside main()
5. Add `printf("Test");` inside while loop in main()
6. Build the project.
   - Use the **Compile / Build** command from the Raspberry Pi Pico extension.
   - Watch the terminal output and make sure the build finishes without errors.
7. Connect the Pico W to your computer using USB.
8. Flash the program to the Pico W using the **Run / Flash** command in the
   Raspberry Pi Pico extension or by manually uploading the .uf2 file.
9. Check the board. The LED should now blink continuously.
10. Connect the **Debug Probe** (hardware) and open the **Serial Monitor**, then look for the output.

### Checklist
- [ ] Blink project created and opened
- [ ] Project builds without errors
- [ ] Program flashed to the Pico W
- [ ] The LED is blinking
- [ ] Serial Monitor output is visible

**If the build or flash failed, what was the error and what fixed it?**

> _Answer:_ The Blink project was created for the Raspberry Pi Pico W.
stdio_init_all() and printf("Test") were added.
The project was built and flashed to the board.
The LED blink was checked and serial output was verified using the Serial Monitor.
>

---

## Exercise 3: Explore PicoBricks

For each hardware module on the PicoBricks board, answer the following
questions:

1. What is the name of this module?
2. What does this module do?
3. Is it an input or output?

### Module 1

| # | Question | Answer |
|---|----------|--------|
| 1 | Name | OLED display|
| 2 | Purpose | display texts, numbers etc|
| 3 | Input or output |output |

| # | Question | Answer |
|---|----------|--------|
| 1 | Name |RGB LED|
| 2 | Purpose | to show rgb light|
| 3 | Input or output |output |

| # | Question | Answer |
|---|----------|--------|
| 1 | Name |Red LED|
| 2 | Purpose | to show red light|
| 3 | Input or output |output |

| # | Question | Answer |
|---|----------|--------|
| 1 | Name |Infrared Sensor|
| 2 | Purpose | to measure distance|
| 3 | Input or output |input |

| # | Question | Answer |
|---|----------|--------|
| 1 | Name | Push button|
| 2 | Purpose | detect user input by press|
| 3 | Input or output |input |

| # | Question | Answer |
|---|----------|--------|
| 1 | Name | Temperature & Humidity sensor|
| 2 | Purpose | TO detect the temperature and humidity around it|
| 3 | Input or output |input |

| # | Question | Answer |
|---|----------|--------|
| 1 | Name | relay module|
| 2 | Purpose | an electrical switch|
| 3 | Input or output |output |

| # | Question | Answer |
|---|----------|--------|
| 1 | Name | motor driver|
| 2 | Purpose | to control dc motors|
| 3 | Input or output |output |

| # | Question | Answer |
|---|----------|--------|
| 1 | Name | buzzer|
| 2 | Purpose | produces sound|
| 3 | Input or output |output |

| # | Question | Answer |
|---|----------|--------|
| 1 | Name | Light sensor|
| 2 | Purpose | senses light by sensing the lightest change in temp|
| 3 | Input or output |input |

| # | Question | Answer |
|---|----------|--------|
| 1 | Name | potentiometer|
| 2 | Purpose | detects user input by adjustable knob|
| 3 | Input or output |input |

_Add more blocks as you write._

---

## Exercise 4: Morse Code

Make a program that blinks `help!` as Morse
code using the LED abstractions in the blink project (`pico_set_led`). How you represent
and translate Morse code is up to you.

Rules:

- dot = 1 time unit (200ms)
- dash = 3 time units
- gap between dot/dash elements within one letter = 1 unit
- gap between letters = 3 units
- gap between words = 7 units

Use the Morse-code reference below and the C++ book/documentation, Google as needed.

Reference: <https://en.wikipedia.org/wiki/Morse_code>

Simply copy the modified .c file(s) containing your solution to the exercise folder.

**Attached file(s):**

> _Filename:_
> morse.c
