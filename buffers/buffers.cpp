#include <array>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <vector>

#include "etl/vector.h"
#include "pico/stdlib.h"

#include "i2c_bus.h"
#include "ssd1306.h"

constexpr std::uint32_t SDA_PIN {4};
constexpr std::uint32_t SCL_PIN {5};
constexpr std::uint32_t I2C_BAUDRATE {100'000};  // 100 kHz

constexpr std::size_t OLED_WIDTH {128};   // pixels
constexpr std::size_t OLED_HEIGHT {64};   // pixels
constexpr std::size_t BITS_PER_BYTE {8};
constexpr std::size_t OLED_BUFFER_BYTES {OLED_WIDTH * OLED_HEIGHT / BITS_PER_BYTE};
constexpr std::size_t OVERSIZED_BUFFER_BYTES {OLED_BUFFER_BYTES + 1};

constexpr std::size_t DIAGONAL_STEP {2};  // the line goes 2 pixels right for each row
constexpr std::uint32_t NAME_COLUMN {40};
constexpr std::uint32_t NAME_PAGE {1};
constexpr std::uint32_t SHOW_MS {2000};

// One bit per pixel. This one has its size fixed when the program is built.
std::array<std::uint8_t, OLED_BUFFER_BYTES> array_framebuffer {};

// TODO 1: define vector_framebuffer, a std::vector of std::uint8_t, and etl_framebuffer,
//         an etl::vector of std::uint8_t that holds at most OLED_BUFFER_BYTES.
std::vector<std::uint8_t> vector_framebuffer;
etl::vector<std::uint8_t, OLED_BUFFER_BYTES> etl_framebuffer;

// Switches one pixel on. Works for every buffer that has [].
template <typename Buffer>
void set_pixel(Buffer& buffer, std::size_t x, std::size_t y)
{
    if (x >= OLED_WIDTH || y >= OLED_HEIGHT)
    {
        return;
    }
    const std::size_t index {x + (y / BITS_PER_BYTE) * OLED_WIDTH};
    buffer[index] |= static_cast<std::uint8_t>(1U << (y % BITS_PER_BYTE));
}

// A border and a diagonal line. The buffer must be OLED_BUFFER_BYTES long.
template <typename Buffer>
void draw_test_pattern(Buffer& buffer)
{
    for (std::size_t i {0}; i < OLED_BUFFER_BYTES; ++i)
    {
        buffer[i] = 0;
    }
    for (std::size_t y {0}; y < OLED_HEIGHT; ++y)
    {
        for (std::size_t x {0}; x < OLED_WIDTH; ++x)
        {
            const bool on_border {x == 0 || x == OLED_WIDTH - 1 || y == 0 ||
                                  y == OLED_HEIGHT - 1};
            if (on_border || x == y * DIAGONAL_STEP)
            {
                set_pixel(buffer, x, y);
            }
        }
    }
}

// Prints where the container is, where its bytes are and how big both are.
template <typename Buffer>
void print_storage(const char* name, const Buffer& buffer)
{
    std::printf("%s\n", name);
    std::printf("  container at  %p\n", static_cast<const void*>(&buffer));
    std::printf("  bytes at      %p\n", static_cast<const void*>(buffer.data()));
    std::printf("  sizeof        %u\n", static_cast<unsigned>(sizeof(buffer)));
    std::printf("  size()        %u\n", static_cast<unsigned>(buffer.size()));
}

// Copies the pixels to the screen and writes the name over them.
void show_framebuffer(hw::Ssd1306& display, const std::uint8_t* pixels, const char* name)
{
    display.clear();
    for (std::size_t y {0}; y < OLED_HEIGHT; ++y)
    {
        for (std::size_t x {0}; x < OLED_WIDTH; ++x)
        {
            const std::size_t index {x + (y / BITS_PER_BYTE) * OLED_WIDTH};
            const auto mask {static_cast<std::uint8_t>(1U << (y % BITS_PER_BYTE))};
            if ((pixels[index] & mask) != 0)
            {
                display.draw_pixel(x, y);
            }
        }
    }
    display.draw_text(NAME_COLUMN, NAME_PAGE, name);
    if (!display.show())
    {
        std::printf("The OLED does not answer\n");
    }
    sleep_ms(SHOW_MS);
}

int main()
{
    stdio_init_all();
    //array_framebuffer.resize(OVERSIZED_BUFFER_BYTES);

    hw::I2cBus bus {i2c0, SDA_PIN, SCL_PIN, I2C_BAUDRATE};
    hw::Ssd1306 display {bus};

    draw_test_pattern(array_framebuffer);
    print_storage("std::array", array_framebuffer);

    // TODO 2: make both new buffers OLED_BUFFER_BYTES long. Draw the test pattern in
    //         them and print their storage.
    vector_framebuffer.resize(OLED_BUFFER_BYTES);
    etl_framebuffer.resize(OLED_BUFFER_BYTES);

    draw_test_pattern(vector_framebuffer);
    draw_test_pattern(etl_framebuffer);

    print_storage("std::vector", vector_framebuffer);
    print_storage("etl::vector", etl_framebuffer);

    // TODO 3: the growth test. Make vector_framebuffer OVERSIZED_BUFFER_BYTES long.
    //         Print its size, its capacity and if its bytes moved. Make etl_framebuffer
    //         that long too, but only if its capacity allows it. Print what happened.
    const auto* old_data {vector_framebuffer.data()};
    const auto old_capacity {vector_framebuffer.capacity()};

    vector_framebuffer.resize(OVERSIZED_BUFFER_BYTES);

    std::printf("\nstd::vector growth test\n");
    std::printf("  size: %u\n", static_cast<unsigned>(vector_framebuffer.size()));
    std::printf("  capacity: %u\n", static_cast<unsigned>(vector_framebuffer.capacity()));
    std::printf("  bytes moved: %s\n",
                old_data != vector_framebuffer.data() ? "yes" : "no");

    print_storage("std::vector after growth", vector_framebuffer);

    std::printf("\netl::vector growth test\n");

    if (etl_framebuffer.capacity() >= OVERSIZED_BUFFER_BYTES)
    {
        etl_framebuffer.resize(OVERSIZED_BUFFER_BYTES);
        std::printf("  resized successfully\n");
    }
    else
    {
        std::printf("  cannot grow: capacity is %u\n",
                    static_cast<unsigned>(etl_framebuffer.capacity()));
    }

    while (true)
    {
        show_framebuffer(display, array_framebuffer.data(), "std::array");
        show_framebuffer(display, vector_framebuffer.data(), "std::vector");
        show_framebuffer(display, etl_framebuffer.data(), "etl::vector");
    }
}
