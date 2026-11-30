
#include <iostream>
#include <cstdint>
#include <cstddef>
#include <limits>

#include "pico/stdlib.h"

using namespace std;

void print_size(const char* name, size_t size) {
    cout << name << ": " << size << " byte(s)" << endl;
}

int main() {
    stdio_init_all();

    print_size("char", sizeof(char));
    print_size("int", sizeof(int));
    print_size("short", sizeof(short));
    print_size("long", sizeof(long));
    print_size("long long", sizeof(long long));
    print_size("unsigned int", sizeof(unsigned int));
    print_size("bool", sizeof(bool));
    print_size("float", sizeof(float));
    print_size("double", sizeof(double));
    print_size("long double", sizeof(long double));
    print_size("char16_t", sizeof(char16_t));
    print_size("size_t", sizeof(size_t));

    cout << "uint8_t minimum: "
         << static_cast<int>(numeric_limits<uint8_t>::min()) << endl;

    cout << "uint8_t maximum: "
         << static_cast<int>(numeric_limits<uint8_t>::max()) << endl;

    uint8_t number = 0;
    cout << "number = " << static_cast<int>(number) << endl;

    number = 255;
    cout << "number = " << static_cast<int>(number) << endl;

    number = 256;
    cout << "number = " << static_cast<int>(number) << endl;

    while (true) {
        tight_loop_contents();
    }

    return 0;
}
