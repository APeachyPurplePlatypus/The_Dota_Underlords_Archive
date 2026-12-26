#pragma once
// src: public/tier0/memoverride.cpp, public/tier0/memalloc.h;
//      imp:tier0.dll!g_pMemAlloc;
//      host.dll:0x1ee380 (calloc, 66B), 0x1ee3d0 (_recalloc, 117B),
//      server.dll:0x9934b0/0x993500, client.dll:0x8d90f0/0x8d9140 (3-DLL shared, exact-refs).
// Derives IMemAllocExtended from read-only tier0_memalloc.h IMemAlloc to expose GetSize at vtable slot 21 (+0xa8).

#include <stddef.h>
#include <stdint.h>

#ifndef SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_NEW
#endif
#include "../tier0_memalloc.h"

class IMemAllocExtended : public IMemAlloc {
public:
    virtual void* Expand_NoLongerSupported(void* pMem, size_t nSize) = 0; // slot 6 (+0x30)
    virtual void* Alloc_Debug2(size_t nSize, const char* pFileName, int nLine, int nTag) = 0; // slot 7 (+0x38)
    virtual void* Realloc_Debug2(void* pMem, size_t nSize, const char* pFileName, int nLine, int nTag) = 0; // slot 8 (+0x40)
    virtual void Free_Debug2(void* pMem, const char* pFileName, int nLine, int nTag) = 0; // slot 9 (+0x48)
    virtual void* Expand_Debug2(void* pMem, size_t nSize, const char* pFileName, int nLine) = 0; // slot 10 (+0x50)
    virtual void* RegionAlloc(int nRegion, size_t nSize) = 0; // slot 11 (+0x58)
    virtual void* RegionAlloc_Debug(int nRegion, size_t nSize, const char* pFileName, int nLine) = 0; // slot 12 (+0x60)
    virtual void* AllocAlign(size_t nSize, size_t nAlign) = 0; // slot 13 (+0x68)
    virtual void* AllocAlign_Debug(size_t nSize, size_t nAlign, const char* pFileName, int nLine) = 0; // slot 14 (+0x70)
    virtual void* ReallocAlign(void* pMem, size_t nSize, size_t nAlign) = 0; // slot 15 (+0x78)
    virtual void* ReallocAlign_Debug(void* pMem, size_t nSize, size_t nAlign, const char* pFileName, int nLine) = 0; // slot 16 (+0x80)
    virtual void FreeAlign(void* pMem) = 0; // slot 17 (+0x88)
    virtual void FreeAlign_Debug(void* pMem, const char* pFileName, int nLine) = 0; // slot 18 (+0x90)
    virtual size_t GetSizeAlign(void* pMem) = 0; // slot 19 (+0x98)
    virtual size_t GetSize_Unused(void* pMem) = 0; // slot 20 (+0xa0)
    virtual size_t GetSize(void* pMem) = 0; // slot 21 (+0xa8)
};

void* MemAlloc_Calloc(size_t count, size_t size);
void* MemAlloc_Recalloc(void* pMem, size_t count, size_t size);
