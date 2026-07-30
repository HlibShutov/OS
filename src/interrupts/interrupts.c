#include "interrupts.h"
#include "../text_mode/print.h"
#include "../serial_ports/serial_ports.h"

struct IDTR idtr;
struct GateDescriptor idt_entries[256];
uint8_t idt[256][8] = {0};

extern void divide_by_zero_exception(void);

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
    struct GateDescriptor isr0 = {
	(uint32_t)&divide_by_zero_exception,
	0x08,
	TrapGate32,
	0,
    };
    idt_entries[0] = isr0;

    for (int i = 0; i < 256; i++) {
	encodeIdtEntry(idt[i], idt_entries[0]);
    }
    idtr.limit = sizeof(idt) - 1;
    idtr.base  = (uint32_t)idt;
}

void divide_by_zero_handler() {
    terminal_writestring("Division by 0\n");
    write_serial_string("Division by 0\n", COM1);
}
