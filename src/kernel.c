/* Check if the compiler thinks you are targeting the wrong operating system. */
#if defined(__linux__)
#error "You are not using a cross-compiler, you will most certainly run into trouble"
#endif

/* This tutorial will only work for the 32-bit ix86 targets. */
#if !defined(__i386__)
#error "This tutorial needs to be compiled with a ix86-elf compiler"
#endif

#include <stdint.h>
#include "text_mode/print.h"
#include "serial_ports/serial_ports.h"
#include "interrupts/pic.h"

uint8_t gdt[3][8];

struct GDTR {
    uint16_t limit;
    uint32_t base;
} __attribute__((packed));
struct GDTR gdtr;

struct multiboot_info {
    uint32_t flags, unused[10], mmap_length, mmap_addr;
} __attribute__((packed));

struct mmap_entry {
    uint32_t size;
    uint64_t addr, len;
    uint32_t type;
} __attribute__((packed));

void kernel_main(uint32_t magic, struct multiboot_info *mb) 
{
	/* Initialize terminal interface */
	terminal_initialize();

	/* init pic */
	PIC_remap(0x20, 0x28);
	__asm__ volatile ("sti");

	/* Newline support is left as an exercise. */
	terminal_writestring("Hello, kernel World!\n");
	terminal_writestring("Testing COM1\n");
	init_port(COM1);
	if (test_port(COM1)) terminal_writestring("COM1 is faulty\n");
	else terminal_writestring("COM1 is not faulty\n");
	write_serial_string("Hello serial\n", COM1);

	if (magic == 0x2BADB002 && (mb->flags & (1 << 6))) {
            uint32_t p = mb->mmap_addr;
            while (p < mb->mmap_addr + mb->mmap_length) {
                struct mmap_entry *e = (void *)p;
                write_serial_hex(e->addr, COM1);
                write_serial_string(" len ", COM1);
                write_serial_hex(e->len, COM1);
                write_serial_string(e->type == 1 ? " usable\n" : " reserved\n", COM1);
                p += e->size + 4;
            }
        }

	// int c;
	// while ((c = read_serial(COM1)) != '\r' || c == '\n') terminal_putchar(c);
	
	// terminal_writestring("Testing IDT descriptor 0\n");
	// __asm__("int $0");
	// __asm__ volatile("int $0x21");

        while (1) {
        }
}

struct GDT {
    uint32_t base;
    uint32_t limit;
    uint8_t access_byte;
    uint8_t flags;
};

void encodeGdtEntry(uint8_t *target, struct GDT source)
{
    // Check the limit to make sure that it can be encoded
    if (source.limit > 0xFFFFF) return;
    
    // Encode the limit
    target[0] = source.limit & 0xFF;
    target[1] = (source.limit >> 8) & 0xFF;
    target[6] = (source.limit >> 16) & 0x0F;
    
    // Encode the base
    target[2] = source.base & 0xFF;
    target[3] = (source.base >> 8) & 0xFF;
    target[4] = (source.base >> 16) & 0xFF;
    target[7] = (source.base >> 24) & 0xFF;
    
    // Encode the access byte
    target[5] = source.access_byte;
    
    // Encode the flags
    target[6] |= (source.flags << 4);
}

void init_gdt() {
    struct GDT gdt_entries[] = {
	{0, 0, 0, 0},
	{0, 0xFFFFF, 0x9A, 0xC}, // Kernel Code segment
	{0, 0xFFFFF, 0x92, 0xC}, // Kernel Data segment
	// {0, 0xFFFFF, 0xFA, 0xC}, // User Data segment
	// {0, 0xFFFFF, 0xF2, 0xC}, // User Data segment
	// TSS
    };
    for (int i = 0; i < 3; i++) {
	encodeGdtEntry(gdt[i], gdt_entries[i]);
    }
    gdtr.limit = sizeof(gdt) - 1;
    gdtr.base  = (uint32_t)gdt;
}
