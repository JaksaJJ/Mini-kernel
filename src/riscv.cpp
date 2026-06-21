//
// Created by marko on 20.4.22..
//

#include "../h/riscv.hpp"

#include "../h/MemAlloc.hpp"
#include "../h/tcb.hpp"
#include "../h/Semaphore.hpp"
#include "../h/SleepingList.hpp"
#include "../h/print.hpp"
#include "../h/ConsoleDriver.hpp"



void Riscv::popSppSpie()
{
    Riscv::mc_sstatus(Riscv::SSTATUS_SPP);
    __asm__ volatile("csrw sepc, ra");
    __asm__ volatile("sret");
}

void Riscv::handleSupervisorTrap()
{
    uint64 code, arg1, arg2, arg3, arg4, arg5;
    __asm__ volatile("mv %0, a0" : "=r"(code));
    __asm__ volatile("mv %0, a1" : "=r"(arg1));
    __asm__ volatile("mv %0, a2" : "=r"(arg2));
    __asm__ volatile("mv %0, a3" : "=r"(arg3));
    __asm__ volatile("mv %0, a4" : "=r"(arg4));
    __asm__ volatile("mv %0, a5" : "=r"(arg5));

    uint64 scause = r_scause();

    if (scause == 0x0000000000000008UL || scause == 0x0000000000000009UL)
    {
        uint64 volatile sepc    = r_sepc() + 4;
        uint64 volatile sstatus = r_sstatus();

        if (code == 0x01)
        {
            uint64 ret = (uint64) MemAlloc::mem_alloc((size_t) arg1);
            __asm__ volatile("mv a0, %0" : : "r"(ret));
        }
        else if (code == 0x02)
        {
            uint64 ret = (uint64) MemAlloc::mem_free((void*) arg1);
            __asm__ volatile("mv a0, %0" : : "r"(ret));
        }
        else if (code == 0x11)
        {
            int ret = TCB::createThread(
                (TCB**)arg1,            //handle
                (TCB::Body)arg2,             //Body
                (void*)arg3,            //Args
                (uint64*)arg4            //stackTop
            );
            __asm__ volatile("mv a0, %0" : : "r"(ret));
        }
        else if (code == 0x12)
        {  // thread_exit
            TCB::running->setFinished(true);
            TCB::dispatch();

        }
        else if (code == 0x13)  // thread_dispatch
        {
            TCB::timeSliceCounter = 0;
            TCB::dispatch();
        }else if (code == 0x21)
        {  // sem_open
            int ret = Semaphore::open((Semaphore**)arg1, (unsigned)arg2);
            __asm__ volatile("mv a0, %0" : : "r"((uint64)ret));
        }
        else if (code == 0x22)
        {  // sem_close
            int ret = Semaphore::close((Semaphore*)arg1);
            __asm__ volatile("mv a0, %0" : : "r"((uint64)ret));
        }
        else if (code == 0x23)
        {  // sem_wait
            int ret = Semaphore::wait((Semaphore*)arg1);
            __asm__ volatile("mv a0, %0" : : "r"((uint64)ret));
        }
        else if (code == 0x24)
        {  // sem_signal
            int ret = Semaphore::signal((Semaphore*)arg1);
            __asm__ volatile("mv a0, %0" : : "r"((uint64)ret));
        }
        else if (code == 0x25)
        {  // sem_wait_n
            int ret = Semaphore::waitN((Semaphore*)arg1, arg2);
            __asm__ volatile("mv a0, %0" : : "r"((uint64)ret));
        }
        else if (code == 0x26)
        {  // sem_signal_n
            int ret = Semaphore::signalN((Semaphore*)arg1, arg2);
            __asm__ volatile("mv a0, %0" : : "r"((uint64)ret));
        }
        else if (code == 0x31)
        {  // time_sleep
            uint64 ticks = arg1;
            if (ticks > 0) {
                TCB::running->setIsSuspended(true);
                SleepingList::add(TCB::running, ticks);
                TCB::dispatch();
            }
            __asm__ volatile("mv a0, %0" : : "r"((uint64)0));
        }
        else if (code == 0x41)  // getc
        {
            int c = ConsoleDriver::getc();
            __asm__ volatile("mv a0, %0" : : "r"((uint64)c));
        }
        else if (code == 0x42)  // putc
        {
            ConsoleDriver::putc((char) arg1);
            __asm__ volatile("mv a0, %0" : : "r"((uint64)0));
        }

        w_sstatus(sstatus);
        w_sepc(sepc);
    }
    else if (scause == 0x8000000000000001UL)
    {
        mc_sip(SIP_SSIP);
        SleepingList::tick();
        ConsoleDriver::drainOutput();
        TCB::timeSliceCounter++;
        if (TCB::timeSliceCounter >= TCB::running->getTimeSlice())
        {
            uint64 volatile sepc    = r_sepc();
            uint64 volatile sstatus = r_sstatus();
            TCB::timeSliceCounter = 0;
            TCB::dispatch();
            w_sstatus(sstatus);
            w_sepc(sepc);
        }
    }
    else if (scause == 0x8000000000000009UL)
    {
        volatile uint64 plic = plic_claim();
        if (plic == CONSOLE_IRQ)
        {
            ConsoleDriver::onExternalInterrupt();
        }
        plic_complete(plic);
    }
    else
    {
        KprintString("UNHANDLED scause=");
        KprintInteger(scause);
        KprintString(" sepc=");
        KprintInteger(r_sepc());
        KprintString("\n");
        while(true) {}
    }
}