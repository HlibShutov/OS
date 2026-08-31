objects = $(addprefix build/, \
	  boot.o interrupts/isr.o text_mode/print.o serial_ports/serial_ports.o \
	  interrupts/interrupts.o interrupts/pic.o kernel.o)

CC = i686-elf-gcc
AS = nasm
CFLAGS = -Wall -Wextra -pedantic -ffreestanding -std=gnu99
CPPFLAGS = -Isrc/include
LDLIBS = -lgcc
LDFLAGS = -T ./src/linker.ld -nostdlib -ffreestanding

all: $(objects)
	$(CC) -o myos $(objects) $(LDLIBS) $(LDFLAGS)

build/%.o : src/%.c
	@mkdir -p $(dir $@)
	$(CC) -c $(CFLAGS) $(CPPFLAGS) $< -o $@

build/%.o : src/%.asm
	@mkdir -p $(dir $@)
	$(AS) -felf32 $< -o $@

clean:
	rm -f $(objects) myos
