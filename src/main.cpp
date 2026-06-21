#include "../h/tcb.hpp"
#include "../h/print.hpp"
#include "../h/riscv.hpp"
#include "../h/syscall_c.hpp"

// ============================================================
// TEST: wait_n / signal_n — FIFO i delimicno zadovoljenje
// ============================================================
// sem pocinje na 0.
//   - threadX: wait_n(3) -- zaspi PRVI, trazi 3
//   - threadY: wait_n(2) -- zaspi DRUGI, trazi 2
//   - threadZ: signal_n(2) -- daje 2 (nedovoljno za X, oba ostaju da cekaju)
//   - threadW: signal_n(2) -- daje jos 2, value=4, sad moze X (3), ostaje 1 za Y
//   - threadV: signal_n(1) -- daje 1, value=2, sad Y moze (treba 2)
//
// Ocekivani redosled budjenja: X PRVI (cim ima 3), pa Y (kad ima jos 2)

sem_t nsem;

void threadX(void*) {
    printString("X: trazim 3 (wait_n)\n");
    sem_wait_n(nsem, 3);
    printString(">>> X: dobio 3, nastavljam\n");
}

void threadY(void*) {
    printString("Y: trazim 2 (wait_n)\n");
    sem_wait_n(nsem, 2);
    printString(">>> Y: dobio 2, nastavljam\n");
}

void threadZ(void*) {
    for (volatile uint64 k = 0; k < 20000000; k++);
    printString("Z: signal_n(2) -- jos uvek nedovoljno za X(3)\n");
    sem_signal_n(nsem, 2);
}

void threadW(void*) {
    for (volatile uint64 k = 0; k < 40000000; k++);
    printString("W: signal_n(2) -- sad X(3) moze da prodje, ostaje 1\n");
    sem_signal_n(nsem, 2);
}

void threadV(void*) {
    for (volatile uint64 k = 0; k < 60000000; k++);
    printString("V: signal_n(1) -- sad Y(2) moze da prodje\n");
    sem_signal_n(nsem, 1);
}

// ============================================================
// REGRESIJA: obican wait/signal i time_sleep i dalje rade
// ============================================================

sem_t regularSem;

void regProducer(void*) {
    for (volatile uint64 k = 0; k < 30000000; k++);
    printString("REG: produced\n");
    sem_signal(regularSem);
}

void regConsumer(void*) {
    sem_wait(regularSem);
    printString("REG: consumed\n");
}

void sleeperTest(void*) {
    printString("SLEEP: idem na spavanje (10)\n");
    time_sleep(10);
    printString("SLEEP: probudjen\n");
}

int main()
{
    TCB* mainThread = new TCB(nullptr, nullptr, nullptr, 2);
    TCB::running = mainThread;

    Riscv::w_stvec((uint64) &Riscv::supervisorTrap);
    Riscv::ms_sstatus(Riscv::SSTATUS_SIE);

    // -------- TEST: wait_n / signal_n --------
    printString("=== TEST: sem_wait_n / sem_signal_n (FIFO) ===\n");
    sem_open(&nsem, 0);

    thread_t tx, ty, tz, tw, tv;
    thread_create(&tx, threadX, nullptr);
    thread_create(&ty, threadY, nullptr);
    thread_create(&tz, threadZ, nullptr);
    thread_create(&tw, threadW, nullptr);
    thread_create(&tv, threadV, nullptr);

    while (!((TCB*)tx)->isFinished() || !((TCB*)ty)->isFinished() ||
           !((TCB*)tz)->isFinished() || !((TCB*)tw)->isFinished() ||
           !((TCB*)tv)->isFinished()) {
        thread_dispatch();
    }
    sem_close(nsem);
    printString("=== TEST gotov ===\n\n");

    // -------- REGRESIJA: obican wait/signal i time_sleep --------
    printString("=== REGRESIJA: wait/signal i time_sleep ===\n");
    sem_open(&regularSem, 0);

    thread_t rp, rc, sl;
    thread_create(&rc, regConsumer, nullptr);
    thread_create(&rp, regProducer, nullptr);
    thread_create(&sl, sleeperTest, nullptr);

    while (!((TCB*)rp)->isFinished() || !((TCB*)rc)->isFinished() ||
           !((TCB*)sl)->isFinished()) {
        thread_dispatch();
    }
    sem_close(regularSem);
    printString("=== REGRESIJA gotova ===\n\n");

    printString("Finished\n");
    return 0;
}