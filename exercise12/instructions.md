# Exercise Session 12

Work through the exercises in order. Write answers in the `_Answer:_` blocks. Commit this
file and your `.cpp` and `.h` files.

There is no more homework. Only exam.

---

## Exercise 1: Three framebuffers

**Goal:** Keep the pixels of the OLED in a `std::array`, a `std::vector` and an
`etl::vector`, and see where each one stores its bytes and what happens when it must grow.

### Instructions

1. Create a project `buffers`. Copy the files inside [`code/sensor/`](code/sensor/),
   [`code/oled/`](code/oled/) and [`code/buffers/`](code/buffers/) into the project
   folder, next to `CMakeLists.txt`. Copy the files, not the three folders: the project
   has no subfolders. `buffers.cpp` replaces the generated one.
2. In `CMakeLists.txt`, add `i2c_bus.cpp` and `ssd1306.cpp` to
   `add_executable(buffers ...)`. Add `hardware_i2c` and `etl::etl` to
   `target_link_libraries`. Paste this under the line `pico_sdk_init()`. It downloads
   ETL, the Embedded Template Library, the first time. That needs the Internet.

   ```cmake
   include(FetchContent)
   FetchContent_Declare(etl
           URL https://github.com/ETLCPP/etl/archive/refs/tags/20.49.0.tar.gz)
   FetchContent_MakeAvailable(etl)
   ```
3. Read `buffers.cpp`. `array_framebuffer` holds one bit for each pixel.
   `draw_test_pattern()` and `print_storage()` are function templates: they take any
   buffer.
   Open the Serial Monitor, build and run. The screen shows a border and a line.
4. Fill in TODO 1. A vector is defined like an array, but without a size:
   `std::vector<std::uint8_t>`. An `etl::vector` gets the largest number of elements it
   can ever hold: `etl::vector<std::uint8_t, OLED_BUFFER_BYTES>`.
5. Fill in TODO 2. Both vectors start empty. `resize(n)` makes a vector `n` elements
   long. Build and run. Fill in the table.
6. In the loop at the end of `main()`, show the other two buffers too. Build and run.
   The screen shows the same picture three times, each with its name.
7. Fill in TODO 3. `data()` gives a pointer to the first byte: keep it before the
   `resize()` and compare it after. `capacity()` is how many elements fit before the
   vector must get new memory. Call `print_storage()` for the `std::vector` again.
   Build and run.
8. Add `array_framebuffer.resize(OVERSIZED_BUFFER_BYTES);` to `main()`. Build. Read the
   error. Remove the line.

| After step 5 | `std::array` | `std::vector` | `etl::vector` |
|---|---|---|---|
| container at | | | |
| bytes at | | | |
| `sizeof` | | | |

### Checklist

- [ ] TODO 1-3 filled in; the table is filled in
- [ ] The screen shows the picture three times
- [ ] The line from step 8 is removed

**The `std::vector` holds 1024 bytes, but its `sizeof` is much smaller. Where are its
bytes? Use the addresses in your table. What is different for the `etl::vector`?**

> _Answer:_
>

**What happened to each of the three buffers when it had to hold 1025 bytes? Which of
them found the problem when the program was built, and which when it ran?**

> _Answer:_
>

**The OLED always needs 1024 bytes. Which of the three fits it best, and why? Give one
case where you would pick each of the other two.**

> _Answer:_
>

**Attached file(s):**

> _Filename:_
>

*Read more (optional): Beginning C++17, Chapter 5 ("Using array<T,N> Containers", "Using
std::vector<T> Containers") and Chapter 19 ("Containers", "Sequence Containers").
Real-Time C++, Sect. 3.11 ("std::array"), pp. 48-49, and Sect. A.6 ("STL Containers"),
pp. 371-373.*

---

## Exercise 2: Commands and alerts

**Goal:** Build, compare and copy the same texts as a `char` array, a `std::string` and
a `std::string_view`, and keep a long text from running over the end of its buffer.

### Instructions

1. Create a project `strings`. Copy [`code/strings.cpp`](code/strings.cpp) into the
   project folder: it replaces the generated one.
2. Read `strings.cpp`. Each cycle builds the command `LED_ON` or `LED_OFF` in
   `c_command`, a `char` array. Open the Serial Monitor, build and run. Every `match`
   is `no`.
3. Fill in TODO 1. `std::strcmp(a, b)` returns 0 if both texts are the same. A
   `std::string` gets more text with `+=` and is compared with `==`. Build and run. The
   red LED is on in every second cycle.
4. Change `c_match` to `c_command == on_command`. Build and run. Look at what
   `match` prints for `char[]` in cycle 0. Change it back.
5. Fill in TODO 2. A `std::string_view` is compared with `==`, like a `std::string`.
   Build and run. The `LED command?` line says `yes`, `yes`, `no`.
6. Remove the `//` in front of `std::strcpy(frame.text, ALERT);`. `std::strcpy()` copies
   a text until its end. It does not know how big `frame.text` is. Build and run. Fill
   in the first column of the table. Put the `//` back.
7. Fill in TODO 3. `std::snprintf(buffer, size, format, ...)` works like `printf`, but
   writes into `buffer`: at most `size` bytes, and the last one is always the `'\0'`
   that ends the text. It returns how many characters the whole text needs.
   `sizeof(frame.text)` is the size. The format is `"#%u: %s"`.
8. `std::to_string(cycle)` makes a `std::string` from a number. `+` joins strings.
   Build and run. Fill in the second column of the table.

| | Step 6 | Step 8 |
|---|---|---|
| Text after `char[16]:` | | |
| canary | | |

### Checklist

- [ ] TODO 1-3 filled in; the table is filled in
- [ ] `is_led_command()` takes a `std::string_view`
- [ ] The `std::strcpy()` line is a comment again; the canary is intact

**In step 4, `c_command == on_command` did not match, but both hold `LED_ON`. What does
`==` compare there? Why does it work for a `std::string`?**

> _Answer:_
>

**`is_led_command()` is called with a `char` array, a `std::string` and `"PING"`. With a
`const std::string&` parameter, what must the program make for two of these calls? What
does a `std::string_view` hold instead?**

> _Answer:_
>

**What did `std::strcpy()` do to the canary in step 6? What did `std::snprintf()` do
with the characters that did not fit, and how can the program tell that some are
missing?**

> _Answer:_
>

**Attached file(s):**

> _Filename:_
>

*Read more (optional): Beginning C++17, Chapter 5 ("Arrays of Characters"), Chapter 7
("A Better Class of String", "Concatenating Strings", "Comparing Strings") and Chapter 8
("String Views: The New Reference-to-const-string", "Using String View Function
Parameters").*

---

## Exercise 3: A heap with holes

**Goal:** Fill the heap, give half of it back and see why a bigger block still does not
fit. Then get the same blocks from a pool of fixed blocks.

### Instructions

1. Create a project `heap`. Copy [`code/heap.cpp`](code/heap.cpp) into the project
   folder: it replaces the generated one.
2. In `CMakeLists.txt`, paste the ETL block from Exercise 1, step 2, under
   `pico_sdk_init()`. Add `etl::etl` to `target_link_libraries`. Add this line at the
   end of the file. With it, the Pico returns `nullptr` when the heap has no room.
   Without it, the Pico stops.

   ```cmake
   target_compile_definitions(heap PRIVATE PICO_MALLOC_PANIC=0)
   ```
3. Read `heap.cpp`. `print_heap()` prints how many bytes of the heap are free.
   `print_block()` prints the address of a block. Open the Serial Monitor, build and
   run.
4. Fill in the first half of TODO 1. `new (std::nothrow) std::uint8_t[BLOCK_BYTES]`
   gives a pointer to a new block, or `nullptr` if there is no memory. Stop at
   `nullptr`, and when `blocks` is full. After the `Got ... blocks` line, call
   `print_heap("Heap full")`.
5. Fill in the second half of TODO 1. `delete[] blocks[i];` gives a block back. Start
   at block 0 and go on in steps of `GIVE_BACK_STEP`. Then call
   `print_heap("Every second block given back")`. Build and run.
6. Fill in TODO 2. Always print a block with `print_block()`. Build and run.
7. Fill in TODO 3. `pool` holds `POOL_BLOCKS` blocks of one size. `pool.allocate()`
   gives a pointer to a free block, `pool.release(pointer)` gives it back. Print
   `pool.available()` before and after you give the blocks back.
8. Build and run. Fill in the table.

| | Free heap bytes |
|---|---|
| At the start | |
| Heap full | |
| Every second block given back | |

### Checklist

- [ ] TODO 1-3 filled in; the table is filled in
- [ ] The big block prints `NO MEMORY`
- [ ] The new block from the pool has the address of the last block given back

**In step 6, far more than 4096 bytes were free. Why did the big block not fit? Use the
addresses of blocks 1 and 3.**

> _Answer:_
>

**The pool gave back a block it had just got back. Why can the pool never end up like
the heap in step 6?**

> _Answer:_
>

**What do you pay for the pool? Think of a text of 20 bytes, and of the memory while no
block is in use.**

> _Answer:_
>

**Attached file(s):**

> _Filename:_
>

*Read more (optional): Beginning C++17, Chapter 6 ("Dynamic Memory Allocation", "The
Stack and the Free Store", "Hazards of Dynamic Memory Allocation", "Fragmentation of the
Free Store"). Real-Time C++, Sect. 6.16 ("Use Custom Memory Management"), p. 137, and
Sect. 10.1 ("Dynamic Memory Considerations"), pp. 205-206.*
