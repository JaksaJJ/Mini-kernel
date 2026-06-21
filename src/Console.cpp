#include "../h/Console.hpp"
#include "../h/print.hpp"


Console::RingBuffer Console::outBuf;
Console::RingBuffer Console::inBuf;

Semaphore* Console::outFreeSlots = nullptr;
Semaphore* Console::outMutex     = nullptr;
Semaphore* Console::inItems      = nullptr;
Semaphore* Console::inMutex      = nullptr;

void Console::init()
{
    Semaphore::open(&outFreeSlots, BUF_SIZE);
    Semaphore::open(&outMutex, 1);
    Semaphore::open(&inItems, 0);
    Semaphore::open(&inMutex, 1);
}

int Console::putc(char c)
{
    Semaphore::wait(outFreeSlots);   // blokira ako je bafer pun
    Semaphore::wait(outMutex);
    outBuf.push(c);
    Semaphore::signal(outMutex);
    return 0;
}

void Console::drainOutput()
{
    int drained = 0;
    while (*(volatile char*)CONSOLE_STATUS & CONSOLE_TX_STATUS_BIT)
    {
        Semaphore::wait(outMutex);
        if (outBuf.isEmpty()) {
            Semaphore::signal(outMutex);
            break;
        }
        char c = outBuf.pop();
        Semaphore::signal(outMutex);
        Semaphore::signal(outFreeSlots);

        *(volatile char*)CONSOLE_TX_DATA = c;
        drained++;
    }
}

int Console::getc()
{
    Semaphore::wait(inItems);        // blokira ako nema znakova
    Semaphore::wait(inMutex);
    char c = inBuf.pop();
    Semaphore::signal(inMutex);
    return (int)(unsigned char)c;
}

void Console::onExternalInterrupt()
{
    // poziva se iz spoljasnjeg prekida -- prozivanje RX bita
    while (*(volatile char*)CONSOLE_STATUS & CONSOLE_RX_STATUS_BIT)
    {
        char c = *(volatile char*)CONSOLE_RX_DATA;
        if (c == '\r') c = '\n';

        Semaphore::wait(inMutex);
        inBuf.push(c);
        Semaphore::signal(inMutex);
        Semaphore::signal(inItems);
    }
}