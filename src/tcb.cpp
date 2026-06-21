//
// Created by marko on 20.4.22..
//

#include "../h/tcb.hpp"
#include "../h/riscv.hpp"
#include "../h/syscall_c.hpp"
#include "../h/MemAlloc.hpp"

TCB *TCB::running = nullptr;

uint64 TCB::timeSliceCounter = 0;

int TCB::createThread(TCB** handle, Body body, void* arg, uint64* stackTop)
{
    TCB *tcb =  new TCB(body, arg, stackTop, TIME_SLICE);
    if (!tcb) return  -1;
    if (handle) *handle = tcb;
    return 0;
}

/*int TCB::createKernelThread(TCB** handle, Body body, void* arg)
{
    // direktna alokacija — BEZ ecall-a, jer smo vec u sistemskom rezimu
    size_t blocks = (DEFAULT_STACK_SIZE + MEM_BLOCK_SIZE - 1) / MEM_BLOCK_SIZE;
    uint64* stack = (uint64*) MemAlloc::mem_alloc(blocks);
    if (!stack) return -1;

    uint64* stackTop = (uint64*)((char*)stack + DEFAULT_STACK_SIZE);

    TCB* tcb = new TCB(body, arg, stackTop, TIME_SLICE, true);   // isKernel=true
    if (!tcb) return -1;

    if (handle) *handle = tcb;
    return 0;
    return 0;
}
*/
void TCB::yield()
{
    __asm__ volatile ("ecall");
}

void TCB::dispatch()
{
    TCB *old = running;
    if (!old->isFinished() && !old->getIsSuspended()) { Scheduler::put(old); }
    running = Scheduler::get();

    TCB::contextSwitch(&old->context, &running->context);
}

void TCB::threadWrapper()
{
    Riscv::popSppSpie();
    running->body(running->args);
    thread_exit();
}
