# Copyright (C) 2026 Austin ADev
#
# This program is free software: you can redistribute it and/or modify
# it under the terms of the GNU General Public License as published by
# the Free Software Foundation, either version 3 of the License, or
# (at your option) any later version.
#
# This program is distributed in the hope that it will be useful,
# but WITHOUT ANY WARRANTY; without even the implied warranty of
# MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
# GNU General Public License for more details.  

#!/bin/bash
set -e
OUT="bin"
mkdir -p "$OUT"

echo "Assembling multiboot header..."
nasm -f elf32 boot/multiboot_header.asm -o $OUT/multiboot_header.o

echo "Assembling 32-bit entry point..."
nasm -f elf32 boot/entry.asm -o $OUT/entry.o

echo "Compiling C kernel..."
nasm -f elf32 kernel/pm/switch.asm -o $OUT/switch.o
gcc -m32 -ffreestanding -fno-pie -O2 -c kernel/kernel.c -o $OUT/kernel.o
gcc -m32 -ffreestanding -fno-pie -O2 -c kernel/pm/pm.c -o $OUT/pm.o
gcc -m32 -ffreestanding -fno-pie -O2 -c utils.c  -o $OUT/utils.o
gcc -m32 -ffreestanding -fno-pie -O2 -c mouse.c  -o $OUT/mouse.o
gcc -m32 -ffreestanding -fno-pie -O2 -c icons.c  -o $OUT/icons.o
gcc -m32 -ffreestanding -fno-pie -O2 -c andgdi/andgdi.c  -o $OUT/andgdi.o
gcc -m32 -ffreestanding -fno-pie -O2 -c andgdi/font.c  -o $OUT/font.o
gcc -m32 -ffreestanding -fno-pie -O2 -c anderx/anderx.c  -o $OUT/anderx.o
gcc -m32 -ffreestanding -fno-pie -O2 -c anderx/themes.c  -o $OUT/themes.o
gcc -m32 -ffreestanding -fno-pie -O2 -c anderx/wm.c  -o $OUT/wm.o
gcc -m32 -ffreestanding -fno-pie -O2 -c desktop/desktop.c -o $OUT/desktop.o

# Apps:
gcc -m32 -ffreestanding -fno-pie -O2 -c desktop/apps/demo.c -o $OUT/demo.o

echo "Linking..."
ld -m elf_i386 -T linker.ld -o $OUT/kernel.elf \
   $OUT/multiboot_header.o $OUT/entry.o $OUT/kernel.o $OUT/pm.o $OUT/switch.o \
   $OUT/utils.o $OUT/mouse.o $OUT/andgdi.o \
   $OUT/anderx.o $OUT/themes.o $OUT/wm.o $OUT/icons.o \
   $OUT/desktop.o $OUT/font.o $OUT/demo.o

echo "Building ISO..."
rm -rf /tmp/anderos-iso
mkdir -p /tmp/anderos-iso/boot/grub
cp $OUT/kernel.elf /tmp/anderos-iso/boot/

cat > /tmp/anderos-iso/boot/grub/grub.cfg << 'EOF'
insmod all_video
set gfxpayload=1024x768x32
set default=0
set timeout=0
menuentry "anderOS" {
    multiboot2 /boot/kernel.elf
    boot
}
EOF

grub-mkrescue -o $OUT/anderOS32.iso /tmp/anderos-iso     

echo "Done! Run: ./run.sh"