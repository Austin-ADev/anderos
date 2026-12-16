// Copyright (C) 2026 Austin ADev
//
// This program is free software: you can redistribute it and/or modify
// it under the terms of the GNU General Public License as published by
// the Free Software Foundation, either version 3 of the License, or
// (at your option) any later version.
//
// This program is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
// GNU General Public License for more details.

#ifndef PM_H
#define PM_H

#ifndef NULL
#define NULL 0
#endif

#define MAX_PROCS 16
#define STACK_SIZE 4096

// Process states
typedef enum { PROC_UNUSED, PROC_READY, PROC_RUNNING, PROC_DEAD } ProcState;

// Process struct
typedef struct {
    // Process IDentification
    int pid;

    // Process State
    int state;

    // Extended Stack Pointer (points to the processes stack)
    unsigned int esp;

    // Extended Instruction Pointer (points to the next instruction for the cpu to execute)
    unsigned int eip;

    // Bottom of the processes stack (tells the kernel where to clean up)
    unsigned char *stack_base;

    // The processes entry function
    void (*entry)(void);

    void *user_data;
} Process;

// Process manager functions
void pm_init(void);
int pm_spawn(void (*entry)(void));
void pm_yield(void);
void pm_kill(int pid);
int pm_current_pid(void);
void pm_exit();

// ASM switcher
void context_switch(unsigned int *old_esp, unsigned int new_esp);


#endif