#!/bin/bash

cd bin/

qemu-system-x86_64 \
  -audiodev pa,id=speaker \
  -machine pcspk-audiodev=speaker \
  -drive format=raw,file=anderOS32.img