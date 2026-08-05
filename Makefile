all:
	nasm -felf32 ./src/boot.asm -o ./build/boot.o
	nasm -felf32 ./src/interrupts/isr.asm -o ./build/isr.o
	i686-elf-gcc -c ./src/text_mode/print.c -o ./build/text_mode.o -std=gnu99 -ffreestanding -O2 -Wall -Wextra
	i686-elf-gcc -c ./src/serial_ports/serial_ports.c -o ./build/serial_ports.o -std=gnu99 -ffreestanding -O2 -Wall -Wextra
	i686-elf-gcc -c ./src/interrupts/interrupts.c -o ./build/interrupts.o -std=gnu99 -ffreestanding -O2 -Wall -Wextra
	i686-elf-gcc -c ./src/interrupts/pic.c -o ./build/pic.o -std=gnu99 -ffreestanding -O2 -Wall -Wextra
	i686-elf-gcc -c ./src/kernel.c -o ./build/kernel.o  -std=gnu99 -ffreestanding -O2 -Wall -Wextra
	i686-elf-gcc -T ./src/linker.ld -o myos \
            -ffreestanding -O2 -nostdlib \
            ./build/boot.o \
            ./build/kernel.o \
            ./build/text_mode.o \
            ./build/serial_ports.o \
            ./build/interrupts.o \
            ./build/isr.o \
            ./build/pic.o \
            -lgcc

clean:
	rm -f ./build/*
	rm myos
