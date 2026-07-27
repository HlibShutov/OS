#include "serial_ports.h"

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
