#pragma once

#include <arch/x86/interrupts.h>
#include <stdint.h>

typedef void (*thread_entry_t)(void *arg);

typedef enum thread_state {
    THREAD_UNUSED = 0,
    THREAD_RUNNING,
    THREAD_READY,
    THREAD_BLOCKED,
    THREAD_FINISHED
} thread_state_t;

typedef struct thread {
    uint32_t id;
    thread_state_t state;
    interrupt_frame_t *frame;
    uint8_t *stack_base;
    char name[32];
    thread_entry_t entry;
    void *arg;
    uint32_t time_slice;
} thread_t;

void scheduler_init(void);
thread_t *scheduler_current_thread(void);
thread_t *thread_create(const char *name, thread_entry_t entry, void *arg);
void scheduler_start(void);
interrupt_frame_t *scheduler_tick(interrupt_frame_t *frame);
void thread_exit(void);
