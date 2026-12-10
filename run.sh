#!/bin/bash
cd "$(dirname "$0")"

qemu-system-x86_64 \
    -cdrom bin/anderOS32.iso \
    -m 256 \
    -net none \
    -serial stdio