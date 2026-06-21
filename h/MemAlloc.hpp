//
// Created by os on 6/12/26.
//

#ifndef OS1_PROJECT_BASE_MEMALLOC_HPP
#define OS1_PROJECT_BASE_MEMALLOC_HPP

#include "../lib/hw.h"

class MemAlloc {
public:
    static void* mem_alloc(size_t size);
    static int mem_free(void* adr);

    struct BlockHeader {
        BlockHeader *next;
        size_t size;
    };
private:
    static BlockHeader *StartFreeMem;
    static void init();
    static int initialized;


};


#endif //OS1_PROJECT_BASE_MEMALLOC_HPP
