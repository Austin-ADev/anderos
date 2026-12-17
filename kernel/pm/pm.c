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

#include "pm.h"
#include "../../utils.h"


static Process procs[MAX_PROCS];
static unsigned char stacks[MAX_PROCS][STACK_SIZE] __attribute__((aligned(16)));

// -1 means that no process is running
static int current_pid = -1;
// Since 0 is reserved for the kernel, 1 is the next
static int next_pid = 1;

// Find next empty slot
static int find_next_ready(void) {
    int start = (current_pid < 0) ? 0 : (current_pid + 1) % MAX_PROCS;
    for (int i = 0; i < MAX_PROCS; i++) {
        int idx = (start + i) % MAX_PROCS;
        if (procs[idx].state == PROC_READY) {
            return idx;
        }
    }
    return -1;
}

// Init the pm, and 0 the table
void pm_init(void) {
    memset(procs, 0, sizeof(procs));
    current_pid = -1;
    next_pid = 1;
}

int pm_spawn(void (*entry)(void)) {
    // Set slot to nothing
    int slot = -1;
    for (int i = 0; i < MAX_PROCS; i++) {
        if (procs[i].state == PROC_UNUSED) {
            slot = i;
            break;
        }
    }
    if (slot == -1) {
        return -1;
    }

    // Reap
    for (int i = 0; i < MAX_PROCS; i++) {
        if ((procs[i].state == PROC_UNUSED || procs[i].state == PROC_DEAD) && i != current_pid) {
            slot = i;
            break;
        }
    }

    procs[slot].pid = next_pid++;
    procs[slot].state = PROC_READY;
    procs[slot].entry = entry;
    procs[slot].user_data = NULL;

    unsigned char *top = &stacks[slot][STACK_SIZE];
    // 36, so pushad has 32, and 4 bytes when it returns
    top -= 36;
    memset(top, 0, 32);
    // Return address:
    *(unsigned int *)(top + 32) = (unsigned int)entry;

    procs[slot].esp = (unsigned int)top;
    procs[slot].stack_base = stacks[slot];

    return procs[slot].pid;
}

void pm_yield(void) {
    // Shift everything to move to the next process
    int old_pid = current_pid;
    int next_slot = find_next_ready();

    // If nothing else to run
    if (next_slot < 0) {
        return;
    }

    // see if running. if its dead, reap it and make it unused
    if (old_pid >= 0 && procs[old_pid].state == PROC_RUNNING) {
        procs[old_pid].state = PROC_READY;
    } else if (old_pid >= 0 && procs[old_pid].state == PROC_DEAD) {
        // reset it (reap it)
        procs[old_pid].state = PROC_UNUSED;
    }

    procs[next_slot].state = PROC_RUNNING;
    current_pid = next_slot;

    // if the old pid is greater than (or equal to) 0, switch
    if (old_pid >= 0) {
        context_switch(&procs[old_pid].esp, procs[next_slot].esp);
    } else {
        // Start a dummy process, as there would be no old esp to save
        unsigned int dummy;
        context_switch(&dummy, procs[next_slot].esp);
    }
}

// Kill a process
void pm_kill(int pid) {
    for (int i = 0; i < MAX_PROCS; i++) {
        if (procs[i].pid == pid && procs[i].state != PROC_UNUSED) {
            // Set state to dead
            procs[i].state = PROC_DEAD;
            return;
        }
    }
}

// Get current pid for killing and exiting
int pm_current_pid(void) {
    return current_pid < 0 ? -1 : procs[current_pid].pid;
}

// Exit process, and mark it dead, and don't try to use it again
void pm_exit(void) {
    // Kill
    pm_kill(pm_current_pid());
    for (;;) {
        // Never schedule again
        pm_yield();
    }
}