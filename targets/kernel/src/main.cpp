#include <runtime/boot.hpp>
extern "C" void kernel(Boot* boot) {
    asm volatile("outb %0, $0xe9" :: "a"('K'));
    boot->pixels[0] = 0xffffff;
}
