#include "kernel.h"
#include "../drivers/serial.h"
#include <stdint.h>
#include <limine.h>

__attribute__((used, section(".limine_requests")))
static volatile uint64_t limine_base_revision[] =
    LIMINE_BASE_REVISION(6);

__attribute__((used, section(".limine_requests_start")))
static volatile uint64_t limine_requests_start_marker[] =
    LIMINE_REQUESTS_START_MARKER;

__attribute__((used, section(".limine_requests_end")))
static volatile uint64_t limine_requests_end_marker[] =
    LIMINE_REQUESTS_END_MARKER;

void kernel_print(const char *message)
{
    serial_print(message);
}

void kernel_main(void)
{
    serial_init();

    kernel_print("\n");
    kernel_print("================================\n");
    kernel_print("       Welcome to MyOwnOS\n");
    kernel_print("================================\n");
    kernel_print("[OK] Serial driver initialized\n");
    kernel_print("[OK] Kernel initialization started\n");
    kernel_print("\nMyOwnOS kernel is running!\n");
}

void kmain(void)
{
    if (!LIMINE_BASE_REVISION_SUPPORTED(limine_base_revision))
    {
        for (;;)
            __asm__ volatile ("cli; hlt");
    }

    kernel_main();

    for (;;)
        __asm__ volatile ("cli; hlt");
}
