//
// Created by os on 6/14/26.
//

#ifndef OS1_PROJECT_BASE_SLEEPINGLIST_HPP
#define OS1_PROJECT_BASE_SLEEPINGLIST_HPP

#include "../lib/hw.h"
#include "../h/tcb.hpp"
#include "../h/MemAlloc.hpp"

class SleepingList
{
public:
    static void add(TCB* tcb, uint64 ticks);

    static void tick();

private:
    struct Node
    {
        TCB* thread;
        uint64 relTime;
        Node* next;
        Node(TCB* t, uint64 relTime):thread(t), relTime(relTime), next(nullptr) {}

        static void* operator new(size_t size) { return MemAlloc::mem_alloc(size); }
        static void operator delete(void* p) { MemAlloc::mem_free(p); }
    };

    static Node* head;
};


#endif //OS1_PROJECT_BASE_SLEEPINGLIST_HPP
