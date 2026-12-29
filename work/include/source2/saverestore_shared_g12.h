#pragma once
// src: RTTI (.?AVCSaveRestoreShared@@ in server.dll & client.dll);
//      disasm server.dll:0x7395d0 / client.dll:0x6f9420 (225 B, 5 ch x2);
//      reads frozen source2/tier1/tier1_symboltable_dtor.h read-only.
// Canonical Source 2 CSaveRestoreShared header.

#include <stddef.h>
#include <stdint.h>

#include "source2/tier1/tier1_symboltable_dtor.h"
#include "source2/tier1/utlstring.h"
#include "source2/tier1/utlvector.h"

struct CSaveRestoreSharedMemory {
    void* m_pMemory;            // +0x00
    int32_t m_nAllocationCount; // +0x08
    int32_t m_nGrowSize;        // +0x0c

    // noinline: matches inlined ~CUtlMemory double-Purge inside ~CSaveRestoreSharedData
    __forceinline ~CSaveRestoreSharedMemory() { Purge(); }

    // noinline: matches inlined CUtlMemory::Purge inside ~CSaveRestoreSharedData
    __forceinline void Purge() {
        if ((m_nGrowSize & static_cast<int32_t>(0xC0000000u)) == 0) {
            if (m_pMemory) {
                g_pMemAlloc->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }
};

struct CSaveRestoreSharedVector {
    int32_t m_Size;                    // +0x00
    CSaveRestoreSharedMemory m_Memory; // +0x08

    // noinline: matches inlined ~CUtlVector double-Purge inside ~CSaveRestoreSharedData
    __forceinline ~CSaveRestoreSharedVector() {
        m_Size = 0;
        m_Memory.Purge();
    }
};
static_assert(sizeof(CSaveRestoreSharedVector) == 0x18, "CSaveRestoreSharedVector size");

struct CSaveRestoreSharedOuterVec {
    int32_t m_Size;            // +0x00
    void* m_pMemory;           // +0x08
    int32_t m_nAllocCount;     // +0x10
    int32_t m_nGrowSize;       // +0x14

    ~CSaveRestoreSharedOuterVec(); // src: server.dll:0x1f0ff0, client.dll:0x1a0350
};
static_assert(sizeof(CSaveRestoreSharedOuterVec) == 0x18, "CSaveRestoreSharedOuterVec size");

struct CSaveRestoreSharedData {
    CSaveRestoreSharedOuterVec m_OuterVec; // +0x00..+0x18
    CSaveRestoreSharedVector m_TableVec;   // +0x18..+0x30
    CUtlSymbolTableCleanup m_SymTable;     // +0x30..+0x88
    int32_t m_nBlockSize;                  // +0x88
    int32_t m_nBlocksPerBlob;              // +0x8c
    int32_t m_nGrowMode;                   // +0x90
    int32_t m_nBlocksAllocated;            // +0x94
    int32_t m_nPeakAlloc;                  // +0x98
    uint16_t m_nAlignment;                 // +0x9c
    uint16_t m_nNumBlobs;                  // +0x9e
    void* m_pHeadOfFreeList;               // +0xa0
    const char* m_pszAllocOwner;           // +0xa8
    void* m_pBlobHeadPrev;                 // +0xb0
    void* m_pBlobHeadNext;                 // +0xb8
    void Format(CUtlVector<CUtlString>& vecLines); // src: server.dll:0xbf8f90, client.dll:0xc1cf00
    void Clear();                                  // src: server.dll:0xbf8e80, client.dll:0xc1cdf0
};
static_assert(offsetof(CSaveRestoreSharedData, m_TableVec) == 0x18, "CSaveRestoreSharedData::m_TableVec");
static_assert(offsetof(CSaveRestoreSharedData, m_SymTable) == 0x30, "CSaveRestoreSharedData::m_SymTable");
static_assert(sizeof(CSaveRestoreSharedData) == 0xc0, "CSaveRestoreSharedData size");

class CSaveRestoreShared {
public:
    virtual ~CSaveRestoreShared(); // src: server.dll:0x7395d0, client.dll:0x6f9420 (??_G, 225 B, 5 ch x2)

    void ResetSharedState(bool bFiltered, const char* pszTag); // src: server.dll:0x73a610, client.dll:0x6fa460 (536 B, 6 ch x2)

    void* m_pGameSystemOwner;           // +0x08
    void* m_pSaveRestoreBlockMgr;       // +0x10
    void* m_pEntityTable;               // +0x18
    void* m_pActiveContext;             // +0x20
    const char* m_pszPrefix;            // +0x28 // src: server.dll:0x739421, 0x73a62f
    bool m_bSpewIO;                     // +0x30 // src: server.dll:0x739544, 0x73a61b
    bool m_bUnknown31;                  // +0x31
    bool m_bUnknown32;                  // +0x32
    CSaveRestoreSharedData* m_pData;    // +0x38
};
static_assert(offsetof(CSaveRestoreShared, m_pData) == 0x38, "CSaveRestoreShared::m_pData");
static_assert(sizeof(CSaveRestoreShared) == 0x40, "CSaveRestoreShared size");
