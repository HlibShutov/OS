#pragma once

#define COM1 (0x3F8)

void init_port(unsigned short port);
int test_port(unsigned short port);
unsigned char inb(unsigned short port);
void outb(unsigned short port, unsigned char val);
