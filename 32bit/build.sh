#!/bin/bash


echo "Assembling bootloader..."
nasm -f bin boot.asm -o boot.bin

echo "Assembling 32-bit entry point..."
nasm -f elf32 entry.asm -o entry.o

echo "Compiling C kernel..."
gcc -m32 -ffreestanding -fno-pie -c kernel.c -o kernel.o
gcc -m32 -ffreestanding -fno-pie -c shell.c -o shell.o
gcc -m32 -ffreestanding -fno-pie -c utils.c  -o utils.o
gcc -m32 -ffreestanding -fno-pie -c mouse.c  -o mouse.o
gcc -m32 -ffreestanding -fno-pie -c andgdi/andgdi.c  -o andgdi.o
gcc -m32 -ffreestanding -fno-pie -c anderx/anderx.c  -o anderx.o

echo "Linking..."
ld -m elf_i386 -T linker.ld -o kernel.elf entry.o kernel.o shell.o utils.o mouse.o andgdi.o anderx.o

echo "Extracting raw binary..."
objcopy -O binary kernel.elf kernel.bin

echo "Building disk image..."
cat boot.bin kernel.bin > anderOS32.img
truncate -s 1440K anderOS32.img

echo "Done! Run: qemu-system-x86_64 -drive format=raw,file=anderOS32.img"