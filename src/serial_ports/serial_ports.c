#include "serial_ports/serial_ports.h"

void outb(unsigned short port, unsigned char val) {
    __asm__ volatile(
	"outb %0, %1"
	:
	: "a"(val), "d"(port)
    );
}

unsigned char inb(unsigned short port) {
    unsigned char result;
    __asm__ volatile(
	"inb %1, %0"
	: "=a"(result)
	: "d"(port)
    );
    return result;
}

void init_port(unsigned short port) {
    outb(port + 1, 0x00); // Disable all interrupts
    outb(port + 3, 0x80); // Set DLAB
    // Set baud rate divisor
    outb(port + 0, 0x03);
    outb(port + 1, 0x00);
    outb(port + 3, 0x03); // Line control register 00000011
    outb(port + 2, 0x07); // FIFO 00000111
    outb(port + 4, 0x0B); // MCR 00001011 DTR, RTS, OUT2
    // port[4] = 0x1B; // 00011011 loop back, DTR, RTS, OUT2
}

int test_port(unsigned short port) {
    outb(port + 4, 0x1B); // enable loop back
    outb(port, 'A');
    if (inb(port) != 'A') return 1;
    outb(port + 4, 0x0B);
    return 0;
}

int is_transmit_empty(unsigned short port) {
   return inb(port + 5) & 0x20;
}

void write_serial(char a, unsigned short port) {
   while (is_transmit_empty(port) == 0);

   outb(port, a);
}

void write_serial_string(const char *s, unsigned short port) {
    while (*s != '\0') write_serial(*(s++), port);
}

void write_serial_hex(const uint32_t val, unsigned short port) {
    write_serial_string("0x", port);
    const char *hex = "0123456789ABCDEF";
    for (int i = 7; i >= 0; i--) {
        write_serial(hex[(val >> (i * 4)) & 0xF], port);
    }
}

int serial_received(unsigned short port) {
   return inb(port + 5) & 1;
}

char read_serial(unsigned short port) {
   while (serial_received(port) == 0);

   return inb(port);
}

void io_wait(void) {
    outb(0x80, 0);
}
