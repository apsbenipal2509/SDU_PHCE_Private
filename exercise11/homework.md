# Exercise Session 11, Homework

Do these after Exercises 1-3, in [`instructions.md`](instructions.md). Write answers in the
`_Answer:_` blocks. Commit this file and your `.cpp` and `.h` files.

Both exercises need the PicoBricks.

---

## Exercise 4: Lambdas for a button

**Goal:** Read the kinds of lambda in a finished showcase, then write your own lambdas
as the callbacks of a button.

### Instructions

1. Create a project `lambdas`. Copy the files inside [`code/lambdas/`](code/lambdas/) and
   [`code/oled/`](code/oled/) into the project folder. `lambdas.cpp` replaces the
   generated one. Copy `i2c_bus.h` and `i2c_bus.cpp` from [`code/sensor/`](code/sensor/)
   to the same place.
2. In `CMakeLists.txt`, add `click_handler.cpp`, `led.cpp`, `rgb_led.cpp`, `i2c_bus.cpp`
   and `ssd1306.cpp` to `add_executable(lambdas ...)`. Add `hardware_i2c` and
   `pico_status_led` to `target_link_libraries`. Add this line at the end, like in
   Session 5:

   ```cmake
   target_compile_definitions(lambdas PRIVATE PICO_DEFAULT_WS2812_PIN=6)
   ```

3. Open the Serial Monitor, build and run. Read `show_lambda_types()` next to its output.
4. Press the button a few times. Read `main()`: every click runs the next callback in
   `callbacks`.
5. Fill in TODO 1. The display has `clear()`, `draw_text(TEXT_COLUMN, TEXT_PAGE, text)`
   and `show()`.
6. Fill in TODO 2 and TODO 3. The LED has `set(false)`, the colored LED has `off()`.
7. Fill in TODO 4. Build and run. Click through the whole list.
8. Fill in TODO 5. `led.is_on()` tells if the LED is on. Build and run.

### Checklist

- [ ] TODO 1-5 filled in
- [ ] The list has seven callbacks; "Combined" does four things; "All off" clears them
- [ ] Your own lambda runs on every click

**Line 4 prints 10, but `value` was already 99 when the lambda ran. Line c) prints 99.
Why?**

> _Answer:_ Line 4 uses [value], which captures a copy of value when the lambda is created. That copy remains 10 even after the original changes to 99. Line c) creates its lambda after value has become 99, so it captures 99.
>

**Line 5 prints `copy = 2, original = 0`. What does `mutable` allow, and what does it
not change?**

> _Answer:_ Mutable allows lambda to modify its own captured-by-values copies. It does not modify the original variables outside the lambda.
>

**In `main()`, the lambdas capture `led`, `rgb` and `display` by reference. Why not by
value? Why are the references still good when the button is pressed, much later?**

> _Answer:_ We capture by reference because we want to operate on the actual hardware objects, not copies. The objects are created inside main() and remain alive while its infinite loop runs, so the references remain valid when the button is pressed.
>

**`callbacks` holds `std::function<void()>`. Why can't it hold function pointers,
`void (*)()`? Which of the lambdas in the list would fit in a function pointer?**

> _Answer:_ A function pointer cannot store captured variables. std::function<void()> can store different callable types, including lambdas with captures, ordinary functions and function objects. Among the seven callbacks, only console_print has no captures and can convert to a void (*)() function pointer.
>

**Attached file(s):**

> _Filename:_ lambdas
>

*Read more (optional): Beginning C++17, Chapter 18 ("Lambda Expressions", "Defining a
Lambda Expression", "Naming a Lambda Closure", "The Capture Clause", "Capturing by
Value", "Capturing by Reference", "Capturing Specific Variables", "The std::function<>
Template"). Real-Time C++, Sect. A.9 ("Lambda Expressions"), pp. 379-380.*

---

## Exercise 5: A function object for an LED

**Goal:** Write a class whose objects are called like a function, and blink the LED with
one.

### Instructions

1. Create a project `functor`. Copy [`code/functor.cpp`](code/functor.cpp) into the
   project folder: it replaces the generated one.
2. Fill in TODO 1. Use a member initializer list for `pin_`. `gpio_init(pin)` and
   `gpio_set_dir(pin, GPIO_OUT)` make a pin an output.
3. Fill in TODO 2. The line is `void operator()(bool on) const`. `gpio_put(pin, on)`
   sets the pin.
4. Fill in TODO 3: `led(true);` switches the LED on. Build and run.
5. In `main()`, below your `LedSwitch`, write the same thing as a lambda. Switch the
   LED off with it: `led_lambda(false);`. Build and run.

   ```cpp
   const auto led_lambda {[pin = LED_PIN](bool on) { gpio_put(pin, on); }};
   ```

### Checklist

- [ ] TODO 1-3 filled in
- [ ] The LED blinks: on with the `LedSwitch`, off with the lambda

**What can a function object do that a plain function can't? Use `LedSwitch` as the
example.**

> _Answer:_ A function object can store its own data. For example, LedSwitch stores the LED pin in pin_, so the same class can control different LEDs using different objects.
>

**`LedSwitch` is a normal class. What makes its objects work like a function? What does
`led(true)` really call?**

> _Answer:_ The overloaded operator() makes an object callable like a function. led(true) actually calls: led.operator()(true);
>

**Compare `LedSwitch` with the lambda from step 5. Which part of the class does
`[pin = LED_PIN]` stand for, and which part does `(bool on) { ... }` stand for?**

> _Answer:_ [pin = LED_PIN] is equivalent to storing pin as a class data member and initializing it in the constructor; (bool on) { ... } is equivalent to the operator()(bool on) member function.
>

**Attached file(s):**

> _Filename:_ functor
>

---

*Read more (optional): Beginning C++17, Chapter 18 ("Function Objects", "Basic Function
Objects", "Parameterized Function Objects", "Defining a Lambda Expression"), and
Chapter 12 ("Function Objects").*
