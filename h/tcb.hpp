//
// Created by marko on 20.4.22..
//

#ifndef OS1_VEZBE07_RISCV_CONTEXT_SWITCH_2_INTERRUPT_TCB_HPP
#define OS1_VEZBE07_RISCV_CONTEXT_SWITCH_2_INTERRUPT_TCB_HPP

#include "../lib/hw.h"
#include "scheduler.hpp"
#include "../h/MemAlloc.hpp"

// Thread Control Block
class TCB
{
public:
    ~TCB() { delete[] stack; }

    bool isFinished() const { return finished; }

    void setFinished(bool value) { finished = value; }

    uint64 getTimeSlice() const { return timeSlice; }

    bool getIsSuspended() const { return suspended; }
    void setIsSuspended(bool value) { suspended = value; }

    bool getWaitSleepTimeout() const { return waitSleepTimeout; }
    void setWaitSleepTimeout(bool value) { waitSleepTimeout = value; }

    using Body = void (*)(void*);

    static int createThread(TCB** handle, Body body, void* arg, uint64* stackTop);

    bool isKernelThread() const { return kernelThread; }
    static int createKernelThread(TCB** handle, Body body, void* arg);

    static void yield();

    static TCB *running;

    static void* operator new(size_t size) { return MemAlloc::mem_alloc(size); }
    static void operator delete(void* p) { MemAlloc::mem_free(p); }

private:
    TCB(Body body = nullptr, void* arg = nullptr, uint64* stackTop = nullptr, uint64 timeSlice = 2, bool isKernel = false) :
    body(body),
    args(arg),
    stack(stackTop),
    context({(uint64) &threadWrapper,
             stackTop != nullptr ? (uint64) stackTop : 0}),
    timeSlice(timeSlice),
    finished(false),
    kernelThread(isKernel)
    {
        if (body != nullptr) { Scheduler::put(this); }
    }

    struct Context
    {
        uint64 ra;
        uint64 sp;
    };

    Body body;
    void* args;
    uint64 *stack;
    Context context;
    uint64 timeSlice;
    bool finished;
    bool suspended = false;
    bool waitSleepTimeout = false;
    bool kernelThread = false;


    friend class Riscv;
    friend class Semaphore;
    friend class SleepingList;
    friend int main();

    static void threadWrapper();

    static void contextSwitch(Context *oldContext, Context *runningContext);

    static void dispatch();

    static uint64 timeSliceCounter;

    static uint64 constexpr STACK_SIZE = 1024;
    static uint64 constexpr TIME_SLICE = 2;
};

#endif //OS1_VEZBE07_RISCV_CONTEXT_SWITCH_2_INTERRUPT_TCB_HPP
