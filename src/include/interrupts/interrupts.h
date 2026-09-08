#pragma once

#include <stdint.h>

struct IDTR {
    uint16_t limit;
    uint32_t base;
} __attribute__((packed));

enum GateType {
    TaskGate = 0x5,
    InterruptGate16 = 0x6,
    TrapGate16 = 0x7,
    InterruptGate32 = 0xE,
    TrapGate32 = 0xF,
};

struct GateDescriptor {
   uint32_t offset;
   uint16_t selector; // a code segment selector in GDT or LDT
   enum GateType type;
   uint8_t  dpl; // privilage
};

struct Registers {
    uint32_t EAX;
    uint32_t ECX;
    uint32_t EDX;
    uint32_t EBX;
    uint32_t ESP;
    uint32_t EBP;
    uint32_t ESI;
    uint32_t EDI;
};
