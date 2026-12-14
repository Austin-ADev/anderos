# This is AnderOS:
I started wanting to make an OS over a year ago (in july, 2025), but I never got far. This time, I'm back with new inspiration, and fresh ideas. 

> AnderOS is a custom operating system written mostly in C, with a bit of x86 assembly here and there. It's being developed from scratch, with the main goal of allowing for an incredibly customizable operating system and desktop environment, and being tuned to anyone's liking.

## My vision:
My vision for AnderOS is stupidly simple:
* The entire purpose of AnderOS down to every line of code is to provide the most customizable and complete experience ever designed.

I'll explain customization features later [here](#customization-features), but the goal is to give control to the user. Obviously since AnderOS is currently in the first development stage, there is no way to customize *in* the operating system yet, but as the userspace becomes more mature, it will eventually allow a complete, full customization of everything. 

## Current Status

AnderOS is currently in early development. The kernel, graphics system (AndGDI), UI library (AnderX), and basic desktop environment are being developed.

Here's a quick overview:

| Component | Status |
|---|---|
| 32-bit protected mode | Done |
| Graphics system | Basic implementation |
| AndGDI graphics library | In development |
| AnderX UI library | In development |
| Desktop environment | Basic implementation |
| Color schemes | 3 available |
| Window manager | In development |
| Full customization system | Planned |
| 64-bit long mode | Planned |

AnderOS is still changing quite often, so expect things to not work, change, or be completely rewritten!

## Gallery

This section contains some images of major things.

<!-- Add screenshots here! Suggested organization:
- Initial desktop
- Dark color scheme
- Light color scheme
- Cool Teal color scheme
- Future desktop and window manager milestones
-->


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

I plan on having themes based on entire ideas, not just a bunch of colors.

Some examples:

**Nature:**

A nature inspired theme with nature looking titlebars, taskbars, icons, and other UI elements. I'm thinking that it could even adapt to the seasons, changing its appearance between spring, summer, autumn, and winter.

**Aviation:**

An aviation-inspired theme with a cockpit-style taskbar, instrument-inspired indicators, custom cursors (I want the F-117 NightHawk to the the default cursor), and window decorations inspired by aircraft cockpits (I love aviation!).

**Time Adaptive:**

I also want to work with themes that adapt to the time of day. Imagine a desktop that changes its appearance throughout the day, from sunrise to afternoon to sunset and eventually nighttime! Titlebars could have gradients, or even animated textures, with moving clouds or something! It could have a stunning picture of a sunset.

These ideas could even be combined! Like the Nature theme could change according to both the season and time of day.

And of course, I want AnderOS to support community-created themes too.

### Customization won't be limited to appearances

I don't want people to pick a cool looking theme and stop there (though they can if they want, but ~boring~).

I want people to customize the desktop as well.

For example, you will be able to:

* Put the taskbar on ANY side of the screen.
* Put window titlebars on ANY side of their windows.
* Choose where the window title appears inside the titlebar.
* Choose where the window buttons (minimize, maximize/restore, close) appear.
* Customize icons and cursors.
* Customize titlebar textures and appearances.
* Combine different color schemes with different themes.

And those are just some examples!

Someone could use the Aviation theme with the Cool Teal color scheme, a taskbar on the left, and window titlebars on the bottom, and the window buttons on the left, while someone else could use Nature with a seasonal appearance, a normal bottom taskbar, and window title in the middle.

**Same OS, different looks**

> [!Important]
> These features are planned, and are *probably* gonna be tweaked. As of December 2026, AnderOS simply has 3 color schemes (Dark, Light, and Cool Teal), and a basic Window Manager with z-ordering, focus, and a close button that doesn't do anything! It also has a basic DE (desktop enviroment, with a toggle color scheme button, and a start button!).

## Documentation:
[Visit the AnderOS Wiki](https://github.com/Austin-ADev/anderos/wiki) for AnderOS docs (not much there; I'm working on it!).

**Planned Docs:**
- **AndGDI:** Basic graphics functions and graphical utility functions.
- **AnderX:** UI things, like: buttons, textboxes, labels, and other ui stuff.
- **Themes:** Theme guides (gonna change when I introduce actual themes!).
- **Desktop:** DE stuff, window related stuff, ect.
- **Kernel:** Kernel layout, and how to use it.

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
