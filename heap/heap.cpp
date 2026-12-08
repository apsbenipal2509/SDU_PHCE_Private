#include <array>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <new>

#include <malloc.h>

#include "etl/pool.h"
#include "pico/stdlib.h"

constexpr std::size_t BLOCK_BYTES {1024};
constexpr std::size_t BIG_BYTES {4 * BLOCK_BYTES};
constexpr std::size_t MAX_BLOCKS {300};   // more than the heap can hold
constexpr std::size_t POOL_BLOCKS {16};
constexpr auto GIVE_BACK_STEP {2U};       // every second block
constexpr std::uint32_t START_MS {2000};  // time to open the Serial Monitor

using Block = std::array<std::uint8_t, BLOCK_BYTES>;

// The linker puts the heap between these two.
extern "C" char __end__;
extern "C" char __StackLimit;

// Prints how much of the heap is free. That is the sum of all free pieces.
void print_heap(const char* when)
{
    const auto heap_bytes {static_cast<unsigned>(&__StackLimit - &__end__)};
    const auto used_bytes {static_cast<unsigned>(mallinfo().uordblks)};
    std::printf("%s: %u of %u heap bytes free\n", when, heap_bytes - used_bytes,
                heap_bytes);
}

// Prints where a block is, or that there was no memory for it.
void print_block(const char* name, const void* block)
{
    if (block != nullptr)
    {
        std::printf("%s: at %p\n", name, block);
    }
    else
    {
        std::printf("%s: NO MEMORY\n", name);
    }
}

int main()
{
    stdio_init_all();
    sleep_ms(START_MS);

    static std::array<std::uint8_t*, MAX_BLOCKS> blocks {};
    auto count {0U};
    print_heap("At the start");

    // TODO 1: fill the heap. Get blocks of BLOCK_BYTES bytes until there is no memory
    for (std::size_t i {0}; i < MAX_BLOCKS; ++i)
    {
        blocks[i] = new (std::nothrow) std::uint8_t[BLOCK_BYTES];

        if (blocks[i] == nullptr)
        {
            break;
        }

        ++count;
    }

    for (std::size_t i {1}; i < count; i += GIVE_BACK_STEP)
    {
        delete[] blocks[i];
    }

    print_heap("After giving back every second block");
    //         left. Keep them in blocks and count them in count. Then give every
    //         second block back.
    std::printf("Got %u blocks of %u bytes\n", count, static_cast<unsigned>(BLOCK_BYTES));

    // TODO 2: ask the heap for one block of BIG_BYTES bytes. Print it with
    auto* big_block = new (std::nothrow) std::uint8_t[BIG_BYTES];

    print_block("Big block", big_block);
    print_block("Block 1", blocks[1]);
    print_block("Block 3", blocks[3]);

    delete[] big_block;
    //         print_block(). Print blocks 1 and 3 too.

    static etl::pool<Block, POOL_BLOCKS> pool;
    std::array<Block*, POOL_BLOCKS> pool_blocks {};

    // TODO 3: the same with a pool. Take all POOL_BLOCKS blocks from pool and keep them
    //         in pool_blocks. Give every second one back. Then take one more block.
    for (std::size_t i {0}; i < POOL_BLOCKS; ++i)
    {
        pool_blocks[i] = pool.allocate();
    }

    for (std::size_t i {1}; i < POOL_BLOCKS; i += GIVE_BACK_STEP)
    {
        pool.release(pool_blocks[i]);
    }

    auto* extra_block = pool.allocate();

    print_block("Extra pool block", extra_block);
    print_block("Last released block", pool_blocks[POOL_BLOCKS - 1]);
    //         Print it and the block you gave back last.

    while (true)
    {
        tight_loop_contents();
    }
}
