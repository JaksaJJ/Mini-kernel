#include "../h/syscall_cpp.hpp"

void Thread::wrapper(void* arg) {
    ((Thread*) arg)->run();
}

Thread::Thread(void (*body)(void *), void *arg) {
    if (body == nullptr)
        this->body = wrapper;
    else
        this->body = body;
    this->arg = arg;
}

Thread::Thread() : Thread(nullptr, this) {}

Thread::~Thread() {
    thread_exit();
}

int Thread::start() {
    return thread_create(&myHandle, body, arg);
}

void Thread::dispatch() {
    thread_dispatch();
}

int Thread::sleep(time_t t) {
    return time_sleep(t);
}

Semaphore::Semaphore(unsigned init) {
    sem_open(&myHandle, init);
}

Semaphore::~Semaphore() {
    sem_close(myHandle);
}

int Semaphore::wait() {
    return sem_wait(myHandle);
}

int Semaphore::signal() {
    return sem_signal(myHandle);
}

PeriodicThread::PeriodicThread(time_t period) : Thread(), period(period) {}

void PeriodicThread::run() {
    while (period != 0) {
        periodicActivation();
        time_sleep(period);
    }
}

void PeriodicThread::terminate() {
    period = 0;
}

char Console::getc() {
    return ::getc();
}

void Console::putc(char c) {
    ::putc(c);
}