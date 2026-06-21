#include "../h/syscall_c.hpp"
#include "../lib/hw.h"

static uint64 syscall(uint64 code, uint64 a1 = 0, uint64 a2 = 0, uint64 a3 = 0, uint64 a4 = 0)
{
    uint64 ret;
    __asm__ volatile (
        "mv a0, %1\n"
        "mv a1, %2\n"
        "mv a2, %3\n"
        "mv a3, %4\n"
        "mv a4, %5\n"
        "ecall\n"
        "mv %0, a0\n"
        : "=r"(ret)
        : "r"(code), "r"(a1), "r"(a2), "r"(a3), "r"(a4)
        : "a0","a1","a2","a3","a4","memory"
    );
    return ret;
}

void* mem_alloc(size_t size)
{
    size_t blocks = (size + MEM_BLOCK_SIZE - 1) / MEM_BLOCK_SIZE;
    return (void*) syscall(0x01, (uint64) blocks);
}

int mem_free(void* ptr)
{
    return (int) syscall(0x02, (uint64) ptr);
}

void thread_dispatch()
{
    syscall(0x13);
}

int thread_create(thread_t* handle, void(*body)(void*), void* arg)
{
    void* stack = mem_alloc(DEFAULT_STACK_SIZE);
    if (!stack) return -1;

    void* stackTop = (char*)stack + DEFAULT_STACK_SIZE;
    return (int) syscall(
        0x11,
        (uint64) handle,
        (uint64) body,
        (uint64) arg,
        (uint64) stackTop
        );
}

int thread_exit()
{
    return (int) syscall(0x12);
}

int sem_open(sem_t* handle, unsigned init)
{
    return (int) syscall(0x21, (uint64)handle, (uint64)init);
}

int sem_close(sem_t handle)
{
    return (int) syscall(0x22, (uint64)handle);
}

int sem_wait(sem_t id)
{
    return (int) syscall(0x23, (uint64)id);
}

int sem_signal(sem_t id)
{
    return (int) syscall(0x24, (uint64)id);
}

int sem_wait_n(sem_t id, unsigned n) {
    return (int) syscall(0x25, (uint64)id, (uint64)n);
}

int sem_signal_n(sem_t id, unsigned n) {
    return (int) syscall(0x26, (uint64)id, (uint64)n);
}

int time_sleep(time_t t)
{
    return (int) syscall(0x31, (uint64) t);
}

void putc(char c)
{
    syscall(0x42, (uint64)(unsigned char)c);
}

char getc() {
    return (char) syscall(0x41);
}

