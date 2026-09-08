#include <stdint.h>
void terminal_initialize(void);
void terminal_writestring(const char* data);
void terminal_putchar(char c);
void terminal_write_hex(const uint32_t val);
