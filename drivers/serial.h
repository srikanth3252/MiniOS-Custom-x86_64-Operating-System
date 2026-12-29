#ifndef MYOWNOS_SERIAL_H
#define MYOWNOS_SERIAL_H

void serial_init(void);
void serial_putchar(char character);
void serial_print(const char *message);

#endif