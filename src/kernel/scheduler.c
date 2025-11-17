#include <kernel/scheduler.h>
#include <stddef.h>
#include <stdint.h>
#include <arch/x86/gdt.h>
#include <arch/x86/interrupts.h>
#include <kernel/console.h>
#include <kernel/panic.h>
#include <string.h>

#define MAX_THREADS 16
#define STACK_SIZE  (4096U * 2U)
#define DEFAULT_TIME_SLICE 5U

static thread_t threads[MAX_THREADS];
static thread_t *current_thread = NULL;
static uint32_t next_thread_id = 1;
static size_t current_index = 0;

static uint8_t thread_stacks[MAX_THREADS][STACK_SIZE] __attribute__((aligned(16)));

static thread_t *pick_next_thread(void);
static interrupt_frame_t *initial_frame(uintptr_t stack_top);
static void thread_entry_wrapper(void) __attribute__((noreturn));
static void idle_thread(void *arg);

void scheduler_init(void)
{
    memset(threads, 0, sizeof(threads));

    threads[0].id = 0;
    threads[0].state = THREAD_RUNNING;
    threads[0].frame = NULL;
    threads[0].stack_base = NULL;
    strcpy(threads[0].name, "bootstrap");
    threads[0].time_slice = DEFAULT_TIME_SLICE;

    current_thread = &threads[0];
    current_index = 0;

    thread_create("idle", idle_thread, NULL);
}

thread_t *scheduler_current_thread(void)
{
    return current_thread;
}

static void thread_prepare_stack(thread_t *thread)
{
    uintptr_t stack_top = (uintptr_t)(thread->stack_base + STACK_SIZE);
    stack_top &= ~(uintptr_t)0xF; /* Align to 16 bytes */
    thread->frame = initial_frame(stack_top);
}

thread_t *thread_create(const char *name, thread_entry_t entry, void *arg)
{
    if (!entry) {
        return NULL;
    }

    for (size_t i = 1; i < MAX_THREADS; ++i) {
        if (threads[i].state == THREAD_UNUSED || threads[i].state == THREAD_FINISHED) {
            thread_t *thread = &threads[i];
            memset(thread, 0, sizeof(*thread));
            thread->id = next_thread_id++;
            thread->state = THREAD_READY;
            thread->entry = entry;
            thread->arg = arg;
            thread->stack_base = thread_stacks[i];
            thread->time_slice = DEFAULT_TIME_SLICE;

            if (name) {
                size_t len = strlen(name);
                if (len >= sizeof(thread->name)) {
                    len = sizeof(thread->name) - 1U;
                }
                memcpy(thread->name, name, len);
                thread->name[len] = '\0';
            } else {
                strcpy(thread->name, "thread");
            }

            memset(thread->stack_base, 0, STACK_SIZE);
            thread_prepare_stack(thread);
            return thread;
        }
    }

    console_printf("No available TCB slots for new thread\n");
    return NULL;
}

void scheduler_start(void)
{
    interrupts_enable();
}

interrupt_frame_t *scheduler_tick(interrupt_frame_t *frame)
{
    if (!current_thread) {
        return frame;
    }

    if (current_thread->state == THREAD_RUNNING) {
        current_thread->frame = frame;
    }

    if (current_thread->state == THREAD_RUNNING && current_thread->time_slice > 0U) {
        current_thread->time_slice--;
    }

    if (current_thread->state == THREAD_FINISHED) {
        current_thread->time_slice = 0;
    }

    if (current_thread->time_slice > 0U && current_thread->state == THREAD_RUNNING) {
        return frame;
    }

    if (current_thread->state == THREAD_RUNNING) {
        current_thread->state = THREAD_READY;
    }

    thread_t *next = pick_next_thread();
    if (!next) {
        current_thread->state = THREAD_RUNNING;
        current_thread->time_slice = DEFAULT_TIME_SLICE;
        return frame;
    }

    next->state = THREAD_RUNNING;
    next->time_slice = DEFAULT_TIME_SLICE;

    thread_t *previous = current_thread;
    current_thread = next;
    current_index = (size_t)(current_thread - threads);

    if (previous->state == THREAD_READY && previous->frame == NULL) {
        previous->frame = frame;
    }

    return next->frame ? next->frame : frame;
}


void thread_exit(void)
{
    interrupts_disable();
    if (current_thread) {
        current_thread->state = THREAD_FINISHED;
        console_printf("Thread %s exited\n", current_thread->name);
    }
    interrupts_enable();

    for (;;) {
        __asm__ volatile ("sti; hlt");
    }
}

static thread_t *pick_next_thread(void)
{
    for (size_t offset = 1; offset <= MAX_THREADS; ++offset) {
        size_t index = (current_index + offset) % MAX_THREADS;
        thread_t *candidate = &threads[index];
        if (candidate->state == THREAD_READY) {
            return candidate;
        }
    }
    return &threads[1];
}

static interrupt_frame_t *initial_frame(uintptr_t stack_top)
{
    uintptr_t frame_addr = stack_top - sizeof(interrupt_frame_t);
    interrupt_frame_t *frame = (interrupt_frame_t *)frame_addr;
    memset(frame, 0, sizeof(*frame));

    frame->gs = GDT_KERNEL_DATA;
    frame->fs = GDT_KERNEL_DATA;
    frame->es = GDT_KERNEL_DATA;
    frame->ds = GDT_KERNEL_DATA;
    frame->eflags = 0x202U; /* IF set */
    frame->cs = GDT_KERNEL_CODE;
    frame->eip = (uint32_t)thread_entry_wrapper;
    frame->esp = (uint32_t)stack_top;
    frame->int_no = 0;
    frame->err_code = 0;

    return frame;
}

static void thread_entry_wrapper(void)
{
    interrupts_enable();

    thread_t *self = scheduler_current_thread();
    if (!self || !self->entry) {
        kernel_panic("Thread wrapper without entry", 0);
    }

    self->entry(self->arg);
    thread_exit();
}

static void idle_thread(void *arg)
{
    (void)arg;
    for (;;) {
        __asm__ volatile ("sti; hlt");
    }
}
