#!/bin/bash

OUT="bin"
mkdir -p "$OUT"

echo "Assembling bootloader..."
nasm -f bin boot.asm -o bin/boot.bin

echo "Assembling 32-bit entry point..."
nasm -f elf32 entry.asm -o bin/entry.o

echo "Compiling C kernel..."
gcc -m32 -ffreestanding -fno-pie -c kernel.c -o bin/kernel.o
gcc -m32 -ffreestanding -fno-pie -c shell.c -o bin/shell.o
gcc -m32 -ffreestanding -fno-pie -c utils.c  -o bin/utils.o
gcc -m32 -ffreestanding -fno-pie -c mouse.c  -o bin/mouse.o
gcc -m32 -ffreestanding -fno-pie -c icons.c  -o bin/icons.o
gcc -m32 -ffreestanding -fno-pie -c andgdi/andgdi.c  -o bin/andgdi.o
gcc -m32 -ffreestanding -fno-pie -c anderx/anderx.c  -o bin/anderx.o
gcc -m32 -ffreestanding -fno-pie -c anderx/themes.c  -o bin/themes.o
gcc -m32 -ffreestanding -fno-pie -c anderx/wm.c  -o bin/wm.o

echo "Linking..."
ld -m elf_i386 -T linker.ld -o bin/kernel.elf bin/entry.o bin/kernel.o bin/shell.o bin/utils.o bin/mouse.o bin/andgdi.o bin/anderx.o bin/themes.o bin/wm.o bin/icons.o

echo "Extracting raw binary..."
objcopy -O binary bin/kernel.elf bin/kernel.bin

echo "Building disk image..."
cat bin/boot.bin bin/kernel.bin > bin/anderOS32.img
truncate -s 1440K bin/anderOS32.img

echo "Done! Run: qemu-system-x86_64 -drive format=raw,file=bin/anderOS32.img"