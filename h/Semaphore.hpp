//
// Created by os on 6/12/26.
//

#ifndef OS1_PROJECT_BASE_SEMAPHORE_HPP
#define OS1_PROJECT_BASE_SEMAPHORE_HPP

#include "../h/tcb.hpp"
#include "../h/scheduler.hpp"

class Semaphore {
public:
    static int open(Semaphore** handle, unsigned init);
    static int close(Semaphore* handle);

    static int wait(Semaphore* handle);
    static int signal(Semaphore* handle);

    static int waitN(Semaphore* handle, uint64 n);
    static int signalN(Semaphore* handle, uint64 n);


private:
    uint64 value;
    bool closed;

    struct WaitNode
    {
        TCB* thread;
        WaitNode* next;
        uint64  needed;

        WaitNode(TCB* t, uint64 need = 1):thread(t), next(nullptr), needed(need){}
    };

    WaitNode* head;
    WaitNode* tail;

    Semaphore(unsigned init):value(init), closed(false), head(nullptr), tail(nullptr){}

    TCB* removeFromWaitList();
    void addToWaitList(TCB* t, uint64 n);

};


#endif //OS1_PROJECT_BASE_SEMAPHORE_HPP
