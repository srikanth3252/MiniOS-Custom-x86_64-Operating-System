
#include "kernel.h"
#include "../drivers/serial.h"

__attribute__((noreturn))
void kernel_panic(const char *message)
{
    kernel_print("\n!!! KERNEL PANIC !!!\n");
    kernel_print(message);
    kernel_print("\nSystem halted.\n");

    while (1)
    {
        __asm__ volatile ("cli; hlt");
    }
}
