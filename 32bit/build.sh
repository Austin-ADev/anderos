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
gcc -m32 -ffreestanding -fno-pie -c icons.c  -o icons.o
gcc -m32 -ffreestanding -fno-pie -c andgdi/andgdi.c  -o andgdi.o
gcc -m32 -ffreestanding -fno-pie -c anderx/anderx.c  -o anderx.o

echo "Linking..."
ld -m elf_i386 -T linker.ld -o kernel.elf entry.o kernel.o shell.o utils.o mouse.o andgdi.o anderx.o icons.o

echo "Extracting raw binary..."
objcopy -O binary kernel.elf kernel.bin

echo "Building disk image..."
cat boot.bin kernel.bin > anderOS32.img
truncate -s 1440K anderOS32.img

echo "Done! Run: qemu-system-x86_64 -drive format=raw,file=anderOS32.img"


# echo "Assembling bootloader..."
# nasm -f bin boot.asm -o bin/boot.bin

# echo "Assembling 32-bit entry point..."
# nasm -f elf32 entry.asm -o /bin/entry.o

# echo "Compiling C kernel..."
# gcc -m32 -ffreestanding -fno-pie -c kernel.c -o /bin/kernel.o
# gcc -m32 -ffreestanding -fno-pie -c shell.c -o /bin/shell.o
# gcc -m32 -ffreestanding -fno-pie -c utils.c  -o /bin/utils.o
# gcc -m32 -ffreestanding -fno-pie -c mouse.c  -o /bin/mouse.o
# gcc -m32 -ffreestanding -fno-pie -c icons.c  -o /bin/icons.o
# gcc -m32 -ffreestanding -fno-pie -c andgdi/andgdi.c  -o /bin/andgdi.o
# gcc -m32 -ffreestanding -fno-pie -c anderx/anderx.c  -o /bin/anderx.o

# echo "Linking..."
# ld -m elf_i386 -T linker.ld -o /bin/kernel.elf /bin/entry.o /bin/kernel.o /bin/shell.o /bin/utils.o /bin/mouse.o /bin/andgdi.o /bin/anderx.o /bin/icons.o

# echo "Extracting raw binary..."
# objcopy -O binary /bin/kernel.elf /bin/kernel.bin

# echo "Building disk image..."
# cat /bin/boot.bin /bin/kernel.bin > /bin/anderOS32.img
# truncate -s 1440K /bin/anderOS32.img

# echo "Done! Run: qemu-system-x86_64 -drive format=raw,file=/bin/anderOS32.img"