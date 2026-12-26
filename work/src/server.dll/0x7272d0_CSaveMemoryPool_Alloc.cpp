// CSaveMemoryPool::Alloc. src: str "CSaveMemory", "...\\src\\public\\tier1\\memstack.h"
#include "source2/entity2saverestore.h"

// server.dll:0x7272d0 (399 B). CMemoryStack::Alloc is expanded here
void* CSaveMemoryPool::Alloc(size_t nCount, size_t nSize) {
    CMemoryStack* pMemory = GetMemory();
    ++m_nRefCount;
    return pMemory->Alloc(static_cast<unsigned>(nCount * nSize), true);
}
