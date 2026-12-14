# This is AnderOS:
I started wanting to make an OS over a year ago (in july, 2025), but I never got far. This time, I'm back with new inspiration, and fresh ideas. 

> AnderOS is a custom operating system written mostly in C, with a bit of x86 assembly here and there. It's being developed from scratch, with the main goal of allowing for an incredibly customizable operating system and desktop environment, and being tuned to anyone's liking.

## My vision:
My vision for AnderOS is stupidly simple:
* The entire purpose of AnderOS down to every line of code is to provide the most customizable and complete experience ever designed.

I'll explain customization features later [here](#customization-features), but the goal is to give control to the user. Obviously since AnderOS is currently in the main development process, there is no way to customize *in* the operating system yet, but as the userspace becomes more mature, it will eventually allow a complete, full customization of everything. 

## Repo structure:
[/anderx](/anderx/): AnderX is my ui/widget library, which also contains the Window Manager.
[/andgdi](/andgdi/): My library that contains my primitive functions.
[/boot](/boot/): The folder containing the ASM code for booting.
[/desktop](/desktop/): The folder containing the basic Desktop Enviroment, and apps.
[kernel.c](kernel.c): kernel entry point; will move into dedicated folder soon.

## Build and run (Using GRUB and QEMU):
### Clone repo:
```bash
git clone https://github.com/Austin-ADev/anderos.git
cd anderos
```
### Linux:

```bash
# Debian/Ubuntu
sudo apt install nasm gcc-multilib grub-pc-bin xorriso qemu-system-i386   
# Fedora
sudo dnf install nasm gcc glibc-devel.i686 libgcc.i686 grub2-tools xorriso qemu-system-x86
# Arch
sudo pacman -S nasm gcc lib32-gcc-libs grub xorriso qemu   
```
##### Build and Run:
```bash
./build.sh && ./run.sh
```

### Windows

#### Option A: WSL2 (recommended)
```powershell
wsl --install -d Ubuntu
```
##### then follow the Linux instructions above

#### Option B: Native (MSYS2)
##### Install MSYS2 from https://www.msys2.org/
##### In MINGW32 shell:
```bash
pacman -S mingw-w64-i686-gcc mingw-w64-i686-binutils nasm xorriso grub
```
##### Install QEMU:
```bash
winget install qemu.qemu
```
##### Build & run:
```bash
./build.sh && ./run.sh
```


## Immediate Checklist
- [x] Switch from `VGA 13h` mode
- [x] Make a **basic** DE (Desktop Enviroment) that can run my windows.
- [ ] Get the Window Manager done. (Getting there!)

## Customization Features:
### My philosophy
I get annoyed when plaforms (apps, OSs, ect although websites are more forgivable) give you something as simple as a dark or light "theme" and call their work done. I like to call those presets "color schemes", as they are just a palette. According to the Merriam-Webster, a theme is the particular subject or idea on which the style of something is based. So a "dark theme" follows this, but on AnderOS, themes are going to be a bit (lot) more. They will offer things from cool looking window titlebars, taskbars, ect, along with layouts of the users choice, such as titlebars on any side of a window, and taskbars on any side of the screen. And then of course simple things like custom icons, cursors ect. 

More simply, AnderOS themes are ***visual***, not a color scheme. I plan on having themes from nature based ones where titlebars and taskbars "adapt" to time of day, and the season, to cool looking aviation cockpit themed ones. It will of course support community themes as well. However, since this is down the road, I am getting things from the window manager to the kernel itself done, so these customizations can be applied.

> [!Important]
> These features are planned, and are subject to be tweaked. As of December 2026, AnderOS simply has 3 color schemes, and a basic Window Manager!

## What is an OS anyway?
An `OS`, or `operating system` is basically the bridge between you and your computer hardware. 

#### According to the [OSDev Wiki](https://wiki.osdev.org/Introduction), an `operating system` is:
software controlling the operation of a computer system and its resources. Among other things, there's one very important criteria common to all operating systems:

> [They must be] Capable of loading and executing user programs providing standardized (hardware-independent) input / output interface for them.

Major functions of operating systems may include:

* Managing memory and other system resources.
* Imposing security and access policies.
* Scheduling and multiplexing processes and threads.
* Launching and closing user programs dynamically.
* Providing a basic user interface and application programmer interface.

An operating system is not:

* The computer hardware.
* A specific application such as a word processor, web browser or game.
* A development environment (though some OSes, such as UCSD Pascal or Smalltalk-80, incorporate an interpreter and IDE).
* A graphical user interface (though many modern operating systems incorporate a GUI as part of the OS).

While most operating systems are distributed with such tools, they are not themselves a necessary part of the OS.

(Thanks for the description, [OSDev Wiki](https://wiki.osdev.org/Introduction)!)

## History of AnderOS (really brief):
I've done a good bit of researching, and I started off with a really basic 16 bit operating system, written in `asm`. It is just a shell, but it helped deepen my understanding of how operating systems work. You can view it in the [/16bit-real-time](/../../tree/16bit-real-time/) branch.

I then swapped to 32 bit `protected mode` which gives more memory management and protectment capibilities to the `CPU`. It also typically adds `privilege rings (0-3)`, which restricts processes from doing things they shouldn't. The "protected" part comes from the CPU being able to prevent one process accessing other memory illegally, which is where the kernel rings (0-3) come in.
I was also using VGA 13h (320px by 200px max, and a 256 color palette), as it is stupidly easy to use. December 10th (2026) I made the big switch to a more modern approach which will give AnderOS access to more colors, and much higher resolutions. The only downside to this is that I have to use GRUB (GRand Unified Bootloader) unless I want to spend weeks making my own complete bootloader -- not happening anytime soon.
Along with that, in the future I will also switch to 64 bit `long mode`, which allows more RAM (memory) than 32 bit's 4GB. 
