#include "../h/MemAlloc.hpp"
#include "../lib/hw.h"

using size_t = decltype(sizeof(0));

void* operator new(size_t n)
{
    size_t blocks = (n + MEM_BLOCK_SIZE - 1) / MEM_BLOCK_SIZE;
    return MemAlloc::mem_alloc(blocks);
}

void* operator new[](size_t n)
{
    size_t blocks = (n + MEM_BLOCK_SIZE - 1) / MEM_BLOCK_SIZE;
    return MemAlloc::mem_alloc(blocks);
}

void operator delete(void* p) noexcept
{
    MemAlloc::mem_free(p);
}

void operator delete[](void* p) noexcept
{
    MemAlloc::mem_free(p);
}