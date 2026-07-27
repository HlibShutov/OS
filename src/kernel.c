/* Check if the compiler thinks you are targeting the wrong operating system. */
#if defined(__linux__)
#error "You are not using a cross-compiler, you will most certainly run into trouble"
#endif

/* This tutorial will only work for the 32-bit ix86 targets. */
#if !defined(__i386__)
#error "This tutorial needs to be compiled with a ix86-elf compiler"
#endif

#include "text_mode/print.h"
#include "serial_ports/serial_ports.h"

void kernel_main(void) 
{
	/* Initialize terminal interface */
	terminal_initialize();

	/* Newline support is left as an exercise. */
	terminal_writestring("Hello, kernel World!\n");
	terminal_writestring("Testing COM1\n");
	init_port(COM1);
	if (test_port(COM1)) terminal_writestring("COM1 is faulty\n");
	else terminal_writestring("COM1 is not faulty\n");
	write_serial_string("Hello serial\n", COM1);
	int c;
	while ((c = read_serial(COM1)) != '\r' || c == '\n') terminal_putchar(c);
}
