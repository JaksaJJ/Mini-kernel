//
// Created by os on 6/21/26.
//

#ifndef OS1_PROJECT_BASE_CONSOLE_HPP
#define OS1_PROJECT_BASE_CONSOLE_HPP

#ifndef CONSOLE_HPP
#define CONSOLE_HPP

#include "../lib/hw.h"
#include "../h/Semaphore.hpp"

class ConsoleDriver {
public:
    static void init();
    static int  putc(char c);
    static int  getc();

    static void drainOutput();        // poziva se iz timer prekida
    static void onExternalInterrupt(); // poziva se iz spoljasnjeg prekida

private:
    static const int BUF_SIZE = 256;

    struct RingBuffer {
        char data[BUF_SIZE];
        int head, tail, count;
        RingBuffer() : head(0), tail(0), count(0) {}
        bool isEmpty() const { return count == 0; }
        bool isFull()  const { return count == BUF_SIZE; }
        void push(char c) {
            if (count == BUF_SIZE) return;   // tiho odbaci ako je puno
            data[tail] = c;
            tail = (tail + 1) % BUF_SIZE;
            count++;
        }
        char pop() {
            if (count == 0) return 0;
            char c = data[head];
            head = (head + 1) % BUF_SIZE;
            count--;
            return c;
        }
    };

    static RingBuffer outBuf;
    static RingBuffer inBuf;

    static Semaphore* outFreeSlots;  // koliko mesta ima u outBuf
    static Semaphore* outMutex;      // zastita pristupa outBuf

    static Semaphore* inItems;       // koliko znakova ima u inBuf
    static Semaphore* inMutex;       // zastita pristupa inBuf
};

#endif

#endif //OS1_PROJECT_BASE_CONSOLE_HPP
