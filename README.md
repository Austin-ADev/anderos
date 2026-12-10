# This is AnderOS:
I started wanting to make an OS over a year ago (in july, 2025), but I never got far. This time, I'm back with new inspiration, and fresh ideas. 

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

Not all operating systems provide all of these functions. Single-tasking systems like MS-DOS would not schedule processes, while embedded systems like eCOS may not have a user interface, or may work with a static set of user programs.

An operating system is not:

* The computer hardware.
* A specific application such as a word processor, web browser or game.
* A suite of utilities (like the GNU tools, which are used in many Unix-derived systems).
* A development environment (though some OSes, such as UCSD Pascal or Smalltalk-80, incorporate an interpreter and IDE).
* A graphical user interface (though many modern operating systems incorporate a GUI as part of the OS).

While most operating systems are distributed with such tools, they are not themselves a necessary part of the OS. Some operating system families, such as GNU/Linux, come in several packaged forms called distributions. While they all share the Linux kernel, distributions may include different suites of system utilities, package managers, and software. Nonetheless, because they rely on the same core kernel architecture, they belong to the same operating system family.

(Thanks for the description, [OSDev Wiki](https://wiki.osdev.org/Introduction)!)

## Back to AnderOS:
I've done a good bit of researching, and I started off with a really basic 16 bit operating system, written in `asm`. It is just a shell, but it helped deepen my understanding of how operating systems work. You can view it in the [/16bit-real-time](/../../tree/16bit-real-time/) branch.

I then swapped to 32 bit `protected mode` which gives more memory management and protectment capibilities to the `CPU`. It also typically adds `privilege rings (0-3)`, which restricts processes from doing things they shouldn't. The "protected" part comes from the CPU being able to prevent one process accessing other memory illegally, which is where the kernel rings (0-3) come in.
I was also using VGA 13h (320px by 200px max, and a 256 color palette), as it is stupidly easy to use. December 10th (2026) I made the big switch to a more modern approach which will give AnderOS access to more colors, and much higher resolutions. The only downside to this is that I have to use GRUB (GRand Unified Bootloader) unless I want to spend weeks making my own complete bootloader -- not happening anytime soon.
Along with that, in the future I will also switch to 64 bit `long mode`, which allows more RAM (memory) than 32 bit's 4GB. 

## Immediate Checklist
- [x] Switch from `VGA 13h` mode
- [ ] Make a **basic** DE (Desktop Enviroment) that can run my windows.
- [ ] Get the Window Manager done.
