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
cd "$(dirname "$0")"

qemu-system-x86_64 \
    -cdrom bin/anderOS32.iso \
    -m 256 \
    -net none \
    -serial stdio