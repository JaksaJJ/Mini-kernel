#include "../h/MemAlloc.hpp"

int MemAlloc::initialized = 0;
MemAlloc::BlockHeader* MemAlloc::StartFreeMem = nullptr;

void MemAlloc::init() {
    StartFreeMem = (BlockHeader*) HEAP_START_ADDR;  // FIX 1: nedostajalo *
    size_t headerBlocks = (sizeof(BlockHeader) + MEM_BLOCK_SIZE - 1) / MEM_BLOCK_SIZE;  // FIX 2: zaokruzeno navis
    StartFreeMem->size = ((size_t)HEAP_END_ADDR - (size_t)HEAP_START_ADDR) / MEM_BLOCK_SIZE - headerBlocks;
    StartFreeMem->next = nullptr;
    initialized = 1;
}

void* MemAlloc::mem_alloc(size_t size) {
    if (!initialized) init();
    if (size == 0) return nullptr;

    //size = (size + MEM_BLOCK_SIZE - 1) / MEM_BLOCK_SIZE;

    size_t headerBlocks = (sizeof(BlockHeader) + MEM_BLOCK_SIZE - 1) / MEM_BLOCK_SIZE;

    BlockHeader* prev = nullptr;
    BlockHeader* curr = StartFreeMem;

    while (curr) {
        if (curr->size < size) {
            prev = curr;
            curr = curr->next;  // FIX 3: bio curr->next, ali curr se nije azurirao u else grani — beskonacna petlja
        } else {
            if (curr->size > size + headerBlocks) {  // FIX 4: precizno headerBlocks
                BlockHeader* leftover = (BlockHeader*)((char*)(curr + 1) + size * MEM_BLOCK_SIZE);
                leftover->size = curr->size - size - headerBlocks;  // FIX 5: bez -1
                leftover->next = curr->next;

                if (prev) prev->next = leftover;
                else      StartFreeMem = leftover;

                curr->size = size;
                curr->next = nullptr;
                return (void*)(curr + 1);
            } else {
                // FIX 6: nedostajao else — kad je size == curr->size, izvuci iz liste i vrati
                if (prev) prev->next = curr->next;
                else      StartFreeMem = curr->next;

                curr->next = nullptr;
                return (void*)(curr + 1);
            }
        }
    }
    return nullptr;
}

int MemAlloc::mem_free(void* ptr) {
    if (ptr == nullptr) return -1;

    BlockHeader* h = (BlockHeader*)ptr - 1;  // FIX 7: bilo +1 umesto -1

    size_t headerBlocks = (sizeof(BlockHeader) + MEM_BLOCK_SIZE - 1) / MEM_BLOCK_SIZE;

    BlockHeader* prev = nullptr;
    BlockHeader* curr = StartFreeMem;

    while (curr && curr < h) {
        prev = curr;
        curr = curr->next;
    }

    h->next = curr;
    if (prev) prev->next = h;
    else      StartFreeMem = h;

    // koalescing napred
    if (h->next) {
        char* endOfH = (char*)(h + 1) + h->size * MEM_BLOCK_SIZE;
        if (endOfH == (char*) h->next) {  // FIX 8: Header -> BlockHeader
            h->size += headerBlocks + h->next->size;
            h->next  = h->next->next;
        }
    }

    // koalescing nazad
    if (prev) {
        char* endOfPrev = (char*)(prev + 1) + prev->size * MEM_BLOCK_SIZE;
        if (endOfPrev == (char*) h) {  // FIX 9: Header -> BlockHeader
            prev->size += headerBlocks + h->size;
            prev->next  = h->next;
        }
    }

    return 0;  // FIX 10: nedostajao return
}