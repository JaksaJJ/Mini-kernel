//
// Created by os on 6/14/26.
//

#include "../h/SleepingList.hpp"
#include "../h/scheduler.hpp"

SleepingList::Node* SleepingList::head = nullptr;

void SleepingList::add(TCB* tcb, uint64 ticks)
{
    Node* prev = nullptr;
    Node* curr = head;

    while (curr && curr->relTime <= ticks) {
        ticks -= curr->relTime;
        prev = curr;
        curr = curr->next;
    }

    Node* node = new Node(tcb, ticks);
    node->next = curr;
    if (prev) prev->next = node;
    else head = node;

    if (curr) curr->relTime -= ticks;
}

void SleepingList::tick()
{
    if (!head) return;

    if (head->relTime > 0) {
        head->relTime--;
    }

    while (head && head->relTime == 0) {
        Node* node = head;
        TCB* t = node->thread;

        head = head->next;

        t->setIsSuspended(false);

        Scheduler::put(t);

        delete node;
    }
}