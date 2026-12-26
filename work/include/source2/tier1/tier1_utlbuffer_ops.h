#pragma once
// src: public/tier1/utlbuffer.h, tier1/utlbuffer.cpp
//      host.dll:0x2a0a60..0x2a0b1e (CUtlBuffer::EnsureCapacity, 190B x3, 5 chunks);
//      3-DLL shared across host, server, client.
// Reconstructed Source 2 header: tier1/tier1_utlbuffer_ops.h (standalone companion header keeping frozen tier1/utlbuffer.h read-only).

#include <stddef.h>
#include <stdint.h>
#include <string.h>

#ifndef SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_NEW
#endif
#include "../tier0_memalloc.h"
#include "utlmemory.h"

struct CUtlBufferByteswapW7O {
    unsigned int m_bSwapBytes : 1; // +0x00 bit 0
    unsigned int m_bBigEndian : 1; // +0x00 bit 1
};
static_assert(sizeof(CUtlBufferByteswapW7O) == 4, "CUtlBufferByteswapW7O size");

struct CUtlBufferMemoryW7O {
    unsigned char* m_pMemory;   // +0x00
    int32_t m_nAllocationCount; // +0x08
    int32_t m_nGrowSize;        // +0x0c

    bool IsExternallyAllocated() const { return (m_nGrowSize & static_cast<int32_t>(0xC0000000u)) != 0; }
    int NumAllocated() const { return m_nAllocationCount; }

    void ConvertToGrowableMemory(int nGrowSize) {
        m_nGrowSize = nGrowSize;
        if (m_nAllocationCount != 0) {
            int nNumBytes = m_nAllocationCount;
            unsigned char* pNew = static_cast<unsigned char*>(g_pMemAlloc->Alloc(static_cast<size_t>(nNumBytes)));
            memcpy(pNew, m_pMemory, static_cast<size_t>(nNumBytes));
            m_pMemory = pNew;
        } else {
            m_pMemory = nullptr;
        }
    }

    void EnsureCapacity(int num) {
        if (m_nAllocationCount >= num) {
            return;
        }
        int32_t extFlags = m_nGrowSize & static_cast<int32_t>(0xC0000000u);
        if ((extFlags & 0x7FFFFFFF) != 0) {
            return;
        }
        m_pMemory = static_cast<unsigned char*>(
            UtlMemory_Realloc(m_pMemory, extFlags == 0, static_cast<int64_t>(num), static_cast<int64_t>(m_nAllocationCount)));
        if ((m_nGrowSize & static_cast<int32_t>(0xC0000000u)) != 0) {
            m_nGrowSize &= 0x3FFFFFFF;
        }
        m_nAllocationCount = num;
    }
};
static_assert(sizeof(CUtlBufferMemoryW7O) == 0x10, "CUtlBufferMemoryW7O size");

class CUtlBufferOps {
public:
    typedef bool (CUtlBufferOps::*UtlBufferOverflowFunc_t)(int nSize);

    CUtlBufferMemoryW7O m_Memory;              // +0x00..+0x10
    int32_t m_Get;                             // +0x10
    int32_t m_Put;                             // +0x14
    uint8_t m_Error;                           // +0x18
    uint8_t m_Flags;                           // +0x19
    uint8_t m_Reserved1a;                      // +0x1a
    uint8_t m_Reserved1b;                      // +0x1b
    int32_t m_nTab;                            // +0x1c
    int32_t m_nMaxPut;                         // +0x20
    int32_t m_nOffset;                         // +0x24
    UtlBufferOverflowFunc_t m_GetOverflowFunc; // +0x28
    UtlBufferOverflowFunc_t m_PutOverflowFunc; // +0x30
    CUtlBufferByteswapW7O m_Byteswap;          // +0x38
    int32_t m_nBufferFlags;                    // +0x3c

    bool IsGrowable() const { return (m_Flags & 2u) != 0; }
    bool IsReadOnly() const { return (m_Flags & 8u) != 0; }

    void EnsureCapacity(int num); // src: host.dll:0x2a0a60 (190B x3, 5 chunks)
};
static_assert(offsetof(CUtlBufferOps, m_GetOverflowFunc) == 0x28, "CUtlBufferOps::m_GetOverflowFunc");
static_assert(offsetof(CUtlBufferOps, m_PutOverflowFunc) == 0x30, "CUtlBufferOps::m_PutOverflowFunc");
static_assert(sizeof(CUtlBufferOps) == 0x40, "CUtlBufferOps size");
