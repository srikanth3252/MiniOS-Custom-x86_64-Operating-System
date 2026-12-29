
#ifndef MYOWNOS_KERNEL_H
#define MYOWNOS_KERNEL_H

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

/* Kernel version */
#define KERNEL_NAME    "MyOwnOS"
#define KERNEL_VERSION "0.1.0"

/* Kernel initialization */
void kernel_main(void);

/* Kernel logging */
void kernel_print(const char *message);

/* Kernel panic */
void kernel_panic(const char *message);

#endif
