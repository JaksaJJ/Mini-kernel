//
// Created by os on 6/12/26.
//

#ifndef OS1_PROJECT_BASE_SYSCALL_C_HPP
#define OS1_PROJECT_BASE_SYSCALL_C_HPP

#include "../lib/hw.h"

class _thread;
typedef _thread* thread_t;

int thread_create(thread_t* handle, void(*body)(void*), void* arg);

int thread_exit();

void thread_dispatch();

void* mem_alloc(size_t size);

int mem_free(void* ptr);

class _sem;
typedef _sem* sem_t;

int sem_open(sem_t* handle, unsigned init);
int sem_close(sem_t handle);
int sem_wait(sem_t id);
int sem_signal(sem_t id);
int sem_wait_n(sem_t id, unsigned n);
int sem_signal_n(sem_t id, unsigned n);

typedef unsigned long time_t;
int time_sleep(time_t);

void putc(char c);
char getc();

#endif //OS1_PROJECT_BASE_SYSCALL_C_HPP
