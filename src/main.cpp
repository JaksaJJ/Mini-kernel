#include "../h/tcb.hpp"
#include "../h/riscv.hpp"
#include "../h/ConsoleDriver.hpp"
#include "../test/printing.hpp"   // za printString, deklarisan ovde

void Idle(void*)
{
    while (true)
    {
        thread_dispatch();
    }
}

void userMain();

void userMainWrapper(void*)
{
    userMain();
}

int main()
{
    TCB* mainThread = new TCB(nullptr, nullptr, nullptr, 2);
    TCB::running = mainThread;

    Riscv::w_stvec((uint64) &Riscv::supervisorTrap);
    Riscv::ms_sstatus(Riscv::SSTATUS_SIE);

    ConsoleDriver::init();

    thread_t idleThread, userThread;
    thread_create(&idleThread, Idle, nullptr);
    thread_create(&userThread, userMainWrapper, nullptr);

    while (!((TCB*)userThread)->isFinished()) {
        thread_dispatch();
    }

    printString("Finished\n");
    return 0;
}