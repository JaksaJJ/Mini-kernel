//
// Created by os on 6/12/26.
//

#include "../h/Semaphore.hpp"
#include "../h/tcb.hpp"
#include "../h/scheduler.hpp"
#include "../h/riscv.hpp"



int Semaphore::open(Semaphore** handle, unsigned init)
{
    Semaphore* sem = new Semaphore(init);
    if (!sem) return -1;
    *handle = sem;
    return 0;
}

int Semaphore::close(Semaphore* handle)
{
    if (!handle) return -1;
    handle->closed = true;

    while (handle->head) {
        TCB* t = handle->removeFromWaitList();
        t->setWaitSleepTimeout(true);
        t->setIsSuspended(false);
        Scheduler::put(t);
    }

    delete handle;
    return 0;
}

int Semaphore::wait(Semaphore* handle)
{
    return waitN(handle, 1);
}

int Semaphore::signal(Semaphore* handle)
{
    return signalN(handle, 1);
}

void Semaphore::addToWaitList(TCB* t, uint64 n) {
    WaitNode* node = new WaitNode(t, n);
    if (!tail) {
        head = tail = node;
    } else {
        tail->next = node;
        tail = node;
    }
}

TCB* Semaphore::removeFromWaitList()
{
    if (!head) return nullptr;

    WaitNode* node = head;
    TCB* t = node->thread;

    head = head->next;
    if (!head) tail = nullptr;

    delete node;
    return t;
}

int Semaphore::waitN(Semaphore* handle, uint64 n)
{
    if (!handle || handle->closed) return -1;
    if (n == 0) return 0;

    if (handle->value >= n) {
        handle->value -= n;
        return 0;
    }

    handle->addToWaitList(TCB::running, n);
    TCB::running->setWaitSleepTimeout(false);
    TCB::running->setIsSuspended(true);
    TCB::dispatch();

    if (TCB::running->getWaitSleepTimeout()) {
        TCB::running->setWaitSleepTimeout(false);
        return -1;
    }
    return 0;
}

int Semaphore::signalN(Semaphore* handle, uint64 n)
{
    if (!handle || handle->closed) return -1;

    handle->value += n;
    while (handle->head && handle->head->needed <= (uint64)handle->value) {
        unsigned needed = handle->head->needed;
        TCB* t = handle->removeFromWaitList();
        handle->value -= needed;
        t->setIsSuspended(false);
        Scheduler::put(t);
    }

    return 0;
}