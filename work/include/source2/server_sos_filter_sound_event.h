#pragma once
// src: RTTI (.?AUCSosFilterStartSoundEventInfo_t@@, .?AUCSosFilterSetSoundEventFieldsInfo_t@@ in server.dll);
//      imp (tier0.dll!g_pMemAlloc);
//      reads gameeventmanager.h read-only.
// Standalone Source 2 server CSosFilterStartSoundEventInfo_t / CSosFilterSetSoundEventFieldsInfo_t header.

#include <stddef.h>
#include <stdint.h>

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "gameeventmanager.h"

void operator delete(void* pMem, size_t nSize) noexcept; // src: server.dll:0xb7f090

class CSosFilterInlineString {
public:
    ~CSosFilterInlineString() {
        m_nLength = 0;
        if (m_nCapacity > 3u) {
            void* pBuf = (m_nCapacity != 0u) ? m_pHeapBuf : nullptr;
            g_pMemAlloc->Free(pBuf);
        }
        m_nCapacity = 3u;
    }

    uint16_t m_nLength;     // +0x00
    uint16_t m_nCapacity;   // +0x02
    uint32_t m_nAlign04;    // +0x04
    union {
        char* m_pHeapBuf;   // +0x08
        char m_szInline[8]; // +0x08
    };
};
static_assert(sizeof(CSosFilterInlineString) == 0x10, "CSosFilterInlineString size");

class CSosFilterParamVector {
public:
    virtual ~CSosFilterParamVector() {}

    uint64_t m_nParamFlags;                // +0x08
    CUtlVectorMemAlloc<void*> m_vecParams; // +0x10..+0x28
};
static_assert(offsetof(CSosFilterParamVector, m_vecParams) == 0x10, "CSosFilterParamVector::m_vecParams");
static_assert(sizeof(CSosFilterParamVector) == 0x28, "CSosFilterParamVector size");

class CSosFilterSoundEventBase {
public:
    virtual ~CSosFilterSoundEventBase() {}

    uint64_t m_nBaseFlags;                    // +0x08
    CSosFilterInlineString m_strFilterName;   // +0x10..+0x20
    uint64_t m_nFilterField20;                // +0x20
    uint64_t m_nFilterField28;                // +0x28
    uint64_t m_nFilterField30;                // +0x30
    uint64_t m_nFilterField38;                // +0x38
    uint64_t m_nFilterField40;                // +0x40
    uint64_t m_nFilterField48;                // +0x48
    int32_t m_nReserved50;                    // +0x50
    CUtlMemoryMemAlloc<void*> m_memTags;      // +0x58..+0x68
    uint64_t m_nFilterField68;                // +0x68
    uint64_t m_nFilterField70;                // +0x70
    uint64_t m_nFilterField78;                // +0x78
    uint64_t m_nFilterField80;                // +0x80
    uint64_t m_nFilterField88;                // +0x88
    uint64_t m_nFilterField90;                // +0x90
    uint64_t m_nFilterField98;                // +0x98
};
static_assert(offsetof(CSosFilterSoundEventBase, m_strFilterName) == 0x10, "CSosFilterSoundEventBase::m_strFilterName");
static_assert(offsetof(CSosFilterSoundEventBase, m_memTags) == 0x58, "CSosFilterSoundEventBase::m_memTags");
static_assert(sizeof(CSosFilterSoundEventBase) == 0xa0, "CSosFilterSoundEventBase size");

// ---- CSosFilterStartSoundEventInfo_t (server.dll:0x405d20, sizeof 0xf0) ----
struct CSosFilterStartSoundEventInfo_t : public CSosFilterSoundEventBase {
    ~CSosFilterStartSoundEventInfo_t() override; // server.dll:0x405d20 (290 B scalar deleting dtor)

    uint64_t m_nStartFieldA0;           // +0xa0
    uint64_t m_nStartFieldA8;           // +0xa8
    uint64_t m_nStartFieldB0;           // +0xb0
    uint64_t m_nStartFieldB8;           // +0xb8
    uint64_t m_nStartFieldC0;           // +0xc0
    CSosFilterParamVector m_Params;     // +0xc8..+0xf0
};
static_assert(offsetof(CSosFilterStartSoundEventInfo_t, m_Params) == 0xc8, "CSosFilterStartSoundEventInfo_t::m_Params");
static_assert(sizeof(CSosFilterStartSoundEventInfo_t) == 0xf0, "CSosFilterStartSoundEventInfo_t size");

// ---- CSosFilterSetSoundEventFieldsInfo_t (server.dll:0x4060f0, sizeof 0xc8) ----
struct CSosFilterSetSoundEventFieldsInfo_t : public CSosFilterSoundEventBase {
    ~CSosFilterSetSoundEventFieldsInfo_t() override; // server.dll:0x4060f0 (290 B scalar deleting dtor)

    CSosFilterParamVector m_Params; // +0xa0..+0xc8
};
static_assert(offsetof(CSosFilterSetSoundEventFieldsInfo_t, m_Params) == 0xa0, "CSosFilterSetSoundEventFieldsInfo_t::m_Params");
static_assert(sizeof(CSosFilterSetSoundEventFieldsInfo_t) == 0xc8, "CSosFilterSetSoundEventFieldsInfo_t size");
