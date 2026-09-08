#pragma once
#include <stdint.h>

#define COM1 (0x3F8)

void init_port(unsigned short port);
int test_port(unsigned short port);
unsigned char inb(unsigned short port);
void outb(unsigned short port, unsigned char val);
void write_serial_string(const char *s, unsigned short port);
char read_serial(unsigned short port);
void io_wait(void);
void write_serial_hex(const uint32_t val, unsigned short port);
