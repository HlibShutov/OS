#include "interrupts/interrupts.h"
#include "interrupts/pic.h"
#include "text_mode/print.h"
#include "serial_ports/serial_ports.h"

struct IDTR idtr;
struct GateDescriptor idt_entries[256];
uint8_t idt[256][8] = {0};
void print_registers(struct Registers *regs);

extern void not_implemented_interrupt(void);
extern void not_implemented_exception(void);
extern void not_implemented_irq(void);
extern void divide_by_zero_exception(void);
extern void irq0_interrupt(void);
extern void irq1_interrupt(void);
extern void irq7_interrupt(void);
extern void irq15_interrupt(void);

void encodeIdtEntry(uint8_t *target, struct GateDescriptor source) {
    if (source.dpl > 3) return;
    target[0] = source.offset & 0xFF;
    target[1] = (source.offset >> 8) & 0xFF;

    target[2] = source.selector & 0xFF;
    target[3] = (source.selector >> 8) & 0xFF;

    target[4] = 0;

    target[5] = 0x80 | ((source.dpl & 0x3) << 5) | (source.type & 0x0F);

    target[6] = (source.offset >> 16) & 0xFF;
    target[7] = (source.offset >> 24) & 0xFF;
}

void init_idt() {
    struct GateDescriptor not_implemented_irq_isr = {
	(uint32_t)&not_implemented_irq,
	0x08,
	InterruptGate32,
	0,
    };
    struct GateDescriptor not_implemented_exception_isr = {
	(uint32_t)&not_implemented_exception,
	0x08,
	TrapGate32,
	0,
    };
    struct GateDescriptor not_implemented_interrupt_isr = {
	(uint32_t)&not_implemented_interrupt,
	0x08,
	InterruptGate32,
	0,
    };
    struct GateDescriptor isr0 = {
	(uint32_t)&divide_by_zero_exception,
	0x08,
	TrapGate32,
	0,
    };
    struct GateDescriptor isr32 = {
	(uint32_t)&irq0_interrupt,
	0x08,
	InterruptGate32,
	0,
    };
    struct GateDescriptor isr33 = {
	(uint32_t)&irq1_interrupt,
	0x08,
	InterruptGate32,
	0,
    };
    struct GateDescriptor isr39 = {
	(uint32_t)&irq7_interrupt,
	0x08,
	InterruptGate32,
	0,
    };
    struct GateDescriptor isr47 = {
	(uint32_t)&irq15_interrupt,
	0x08,
	InterruptGate32,
	0,
    };
    for (int i = 0; i < 32; idt_entries[i++] = not_implemented_exception_isr) ;
    for (int i = 32; i < 48; idt_entries[i++] = not_implemented_irq_isr) ;
    for (int i = 48; i < 256; idt_entries[i++] = not_implemented_interrupt_isr) ;
    idt_entries[0] = isr0;
    idt_entries[32] = isr32;
    idt_entries[33] = isr33;
    idt_entries[39] = isr39;
    idt_entries[47] = isr47;

    for (int i = 0; i < 256; i++) {
	encodeIdtEntry(idt[i], idt_entries[i]);
    }
    idtr.limit = sizeof(idt) - 1;
    idtr.base  = (uint32_t)idt;
}

void divide_by_zero_handler() {
    terminal_writestring("Division by 0\n");
    write_serial_string("Division by 0\n", COM1);
    for (;;) __asm__ volatile("cli; hlt");
}

void irq7_handler() {
    terminal_writestring("IRQ 7\n");
    write_serial_string("IRQ 7\n", COM1);
    uint16_t irr = pic_get_isr();
    if (irr & (1 << 7)) {
	// handle LPT1
	PIC_sendEOI(7);
    } else {
        terminal_writestring("spurious on master\n");
        write_serial_string("spurious on master\n", COM1);
    }
}

void irq15_handler() {
    terminal_writestring("IRQ 15\n");
    write_serial_string("IRQ 15\n", COM1);
    uint16_t irr = pic_get_isr();
    if (irr & (1 << 15)) {
	// handle secondary ATA hard disk
	PIC_sendEOI(15);
    } else {
	PIC_sendEOI(0);
    }
}
void irq0_handler() {
    // terminal_writestring("Timer interrupt\n");
    // write_serial_string("Timer interrupt\n", COM1);
    PIC_sendEOI(0);
}

void irq1_handler() {
    inb(0x60);
    terminal_writestring("Keyboard interrupt\n");
    write_serial_string("Keyboard interrupt\n", COM1);
    PIC_sendEOI(1);
}

//32-48
void not_implemented_irq_handler(struct Registers *regs) {
    terminal_writestring("Not implemented interrupt ISR\n");
    write_serial_string("Not implemented interrupt ISR\n", COM1);
    print_registers(regs);
    PIC_sendEOI((pic_get_isr() & 0xFF00) ? 8 : 0);
}

//0-32
void not_implemented_exception_handler(struct Registers *regs) {
    terminal_writestring("Not implemented exception ISR\n");
    write_serial_string("Not implemented exception ISR\n", COM1);
    print_registers(regs);
    for (;;) __asm__ volatile("cli; hlt");
}

//48-255
void not_implemented_interrupt_handler(struct Registers *regs) {
    terminal_writestring("Not implemented interrupt ISR\n");
    write_serial_string("Not implemented interrupt ISR\n", COM1);
    print_registers(regs);
}

void print_register(const char *reg, uint32_t val) {
    terminal_writestring(reg); terminal_write_hex(val); terminal_writestring("\n");
    write_serial_string(reg, COM1); write_serial_hex(val, COM1); write_serial_string("\n", COM1);
}
void print_registers(struct Registers *regs) {
    print_register("EAX ", regs->EAX);
    print_register("ECX ", regs->ECX);
    print_register("EDX ", regs->EDX);
    print_register("EBX ", regs->EBX);
    print_register("ESP ", regs->ESP);
    print_register("EBP ", regs->EBP);
    print_register("ESI ", regs->ESI);
    print_register("EDI ", regs->EDI);
}
