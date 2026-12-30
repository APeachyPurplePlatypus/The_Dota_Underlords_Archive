#pragma once
// src: RTTI + verified Source 2 tier1 container layouts (CUtlString, CUtlMemory, CUtlVector, CBaseHandle/CHandle; verified in host.dll:0x1bd6d0, server.dll:0x1f7910, 0x3a2e60, 0x372e40, 0x31f1b0)

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <new>

#include "tier1/utlvector.h"

// CUtlString: canonical declaration in tier1/utlstring.h (i8, 2026-11-28)
#include "tier1/utlstring.h"

// src: public SDK tier1/utlsymbollarge.h (default constructor stores UTL_INVAL_SYMBOL_LARGE = 0; construction from the
//      pooled string pointer); server.dll 0x956850 (CAISound constructor in the schema class ops zeroes
//      m_iszProxyEntityName before the body), so1 REQUEST 2026-11-28
struct CUtlSymbolLarge {
#ifndef SOURCE2_UTLSYMBOLLARGE_LEGACY_AGGREGATE // defined by the sources listed in work/notes/legacy-header-users.md
    CUtlSymbolLarge() : m_pString(nullptr) {}
    CUtlSymbolLarge(const char* pString) : m_pString(pString) {}
    // src: public Source 2 SDK tier1/utlsymbollarge.h (user-written copy assignment preserves store order in CEntityIOOutput::ParseEventAction server:0xb34fc0 / client:0xa6b8b0)
    CUtlSymbolLarge& operator=(const CUtlSymbolLarge& src) { m_pString = src.m_pString; return *this; }
#endif
#ifdef SOURCE2_UTLSYMBOLLARGE_USER_COPY
    // src: public Source 2 SDK tier1/utlsymbollarge.h has a copy constructor and an assignment operator, so the shipped class
    //      is not trivially copyable: std::sort over elements that hold two of them copies field by field and moves them in
    //      loops (server.dll:0x9d5fb0, 0x9d6150, 0x9d6ea0 match only with both). Opt-in: with it a by-value parameter is
    //      passed by reference, which the older sources do not expect.
    CUtlSymbolLarge(const CUtlSymbolLarge& src) : m_pString(src.m_pString) {}
#endif
    // src: public Source 2 SDK tier1/utlsymbollarge.h (pointer identity)
    bool operator==(const CUtlSymbolLarge& src) const { return m_pString == src.m_pString; }
    bool operator!=(const CUtlSymbolLarge& src) const { return m_pString != src.m_pString; }
    // src: public Source SDK tier1/utlsymbollarge.h String() ("" for the invalid symbol): server.dll:0x9bbdb0. The early return
    //      is the SDK form; with `?:` a loop that searches by name is laid out differently (server.dll:0x151cb0).
    const char* String() const
    {
        if (!m_pString)
            return "";
        return m_pString;
    }
    const char* m_pString;
};
static_assert(sizeof(CUtlSymbolLarge) == 0x08, "CUtlSymbolLarge size mismatch");

// src: schema (CUtlStringToken fields are 4 bytes: dac_modifier.h m_classToken, CBasePlayer m_surfaceProps);
//      server.dll 0x3b88b0 CEnvTimeOfDay2::GetFloat(CUtlStringToken, float) and 0x43de40 CInfoData::QueryVector
//      receive the token by value in edx (m1 REQUEST 2026-11-28); public Source 2 SDK tier1/utlstringtoken.h
struct CUtlStringToken {
    // src: public Source 2 SDK tier1/utlstringtoken.h. Its operator== is left out: it compares the other token first, but
    //      the hash tables in client.dll:0x7ca460, 0x7e7b20 and server.dll:0x6f1490 compare this one first.
    CUtlStringToken(uint32_t nHashCode = 0) : m_nHashCode(nHashCode) {}
    bool operator!=(const CUtlStringToken& other) const { return other.m_nHashCode != m_nHashCode; } // server.dll:0x78c1e0
    bool operator<(const CUtlStringToken& other) const { return m_nHashCode < other.m_nHashCode; }
    uint32_t m_nHashCode;
};
static_assert(sizeof(CUtlStringToken) == 0x04, "CUtlStringToken size mismatch");

// guess: name. The 16-byte {hash, debug name} pair that this header used to call CUtlStringToken; always passed by
// pointer to the KeyValues3 / ability-special member lookups (same shape as tier1/kv3.h CKV3MemberName).
struct CUtlStringTokenNamed {
    uint32_t m_nHashCode;
    const char* m_pDebugName;
};
static_assert(sizeof(CUtlStringTokenNamed) == 0x10, "CUtlStringTokenNamed size mismatch");

static_assert(sizeof(CUtlMemory<int>) == 0x10, "CUtlMemory size mismatch");
static_assert(offsetof(CUtlVector<int>, m_Memory) == 0x08, "CUtlVector::m_Memory offset mismatch");
static_assert(sizeof(CUtlVector<int>) == 0x18, "CUtlVector size mismatch");

// CUtlVectorFixedGrowable: SDK form in tier1/utlvector.h (hs2, 2026-11-29; was a member-less layout stand-in here)

struct CUtlMemoryRaw {
    void* m_pMemory;
    int32_t m_nAllocationCount;
    int32_t m_nGrowSize;
};
static_assert(sizeof(CUtlMemoryRaw) == 0x10, "CUtlMemoryRaw size mismatch");

struct CUtlVectorRaw {
    int32_t m_Size;
    CUtlMemoryRaw m_Memory;
};
static_assert(sizeof(CUtlVectorRaw) == 0x18, "CUtlVectorRaw size mismatch");

struct CUtlRBTreeRaw {
    void* m_LessFunc;
    CUtlMemoryRaw m_Elements;
    uint16_t m_Root;
    uint16_t m_NumElements;
    uint16_t m_FirstFree;
    uint16_t m_LastAlloc;
    void* m_pElements;
};
static_assert(sizeof(CUtlRBTreeRaw) == 0x28, "CUtlRBTreeRaw size mismatch");

struct CUtlLeanVectorRaw {
    void* m_pMemory;
    uint16_t m_nCount;
    uint16_t m_nCapacityAndFlags;
    int32_t m_nReserved;
};
static_assert(sizeof(CUtlLeanVectorRaw) == 0x10, "CUtlLeanVectorRaw size mismatch");

struct CUtlHashMapLargeRaw {
    CUtlMemoryRaw m_Memory;
    int32_t m_nElementCount;
    int32_t m_nBucketCount;
    void* m_pBuckets;
};
static_assert(sizeof(CUtlHashMapLargeRaw) == 0x20, "CUtlHashMapLargeRaw size mismatch");

class CBaseEntity;
class CEntityInstance; // entity_common.h

// src: schema (work/schemas/server.dll.json CEntityIdentity, sizeof 0x78)
class CEntityIdentity {
public:
    CBaseEntity* m_pInstance;            // +0x00
    void* m_pClass;                      // +0x08
    uint32_t m_EHandle;                  // +0x10
    int32_t m_nameStringableIndex;       // +0x14
    const char* m_name;                  // +0x18
    const char* m_designerName;          // +0x20
    uint64_t m_nReserved28;              // +0x28
    uint32_t m_flags;                    // +0x30
    uint32_t m_nFlagsHigh;               // +0x34
    uint32_t m_fDataObjectTypes;         // +0x38
    int32_t m_PathIndex[5];              // +0x3c
    CEntityIdentity* m_pPrev;            // +0x50
    CEntityIdentity* m_pNext;            // +0x58
    CEntityIdentity* m_pPrevByClass;     // +0x60
    CEntityIdentity* m_pNextByClass;     // +0x68
    void* m_pId;                         // +0x70

    // public Source 2 entityidentity.h name; body = the designer-name symbol's String() ("" for a null symbol).
    // src: client.dll:0x2599e0 (out-of-line copy: `mov rdx,[rcx+0x20]; lea rax,""; test rdx,rdx; cmovne rax,rdx`)
    const char* GetClassname() const { return m_designerName ? m_designerName : ""; }
    int Save(class ISaveFull& save); // src: server.dll:0xb15bb0, called at 0x95a27e
    // guess: name and parameter. client.dll:0xa6a710 (138 B): frees the per-identity allocations; the second one is
    // kept when the flag is set.
    void ReleaseAttachedData(bool bKeepSecond);
    void FindOutputs(const char* pszOutputName, CUtlVector<class CEntityIOOutput*>* pOutputs); // src: server.dll:0xb153d0
};
static_assert(offsetof(CEntityIdentity, m_EHandle) == 0x10, "CEntityIdentity::m_EHandle offset mismatch");
static_assert(offsetof(CEntityIdentity, m_name) == 0x18, "CEntityIdentity::m_name offset mismatch");
static_assert(offsetof(CEntityIdentity, m_flags) == 0x30, "CEntityIdentity::m_flags offset mismatch");
static_assert(offsetof(CEntityIdentity, m_pPrev) == 0x50, "CEntityIdentity::m_pPrev offset mismatch");
static_assert(sizeof(CEntityIdentity) == 0x78, "CEntityIdentity size mismatch");

// src: RTTI (CConcreteEntityList chunk lookup at +0x08 used by CBaseHandle::Get)
class CConcreteEntityListView {
public:
    void* m_pVTableOrOwner;              // +0x00
    CEntityIdentity* m_pChunks[64];      // +0x08

    CEntityIdentity* GetIdentity(uint32_t i) const {
        CEntityIdentity* c = m_pChunks[i / 512];
        if (!c) return nullptr;
        return &c[i % 512];
    }

    CBaseEntity* GetEntityInstance(class CBaseHandle h) const;
};
static_assert(offsetof(CConcreteEntityListView, m_pChunks) == 0x08, "CConcreteEntityListView::m_pChunks offset mismatch");

extern CConcreteEntityListView* g_pEntityList;

class CBaseHandle {
public:
    static constexpr uint32_t INVALID_EHANDLE_INDEX = 0xFFFFFFFFu;
    static constexpr uint32_t ENT_ENTRY_MASK = 0x7FFFu;
    static constexpr uint32_t NUM_SERIAL_NUM_SHIFT_BITS = 15u;

    CBaseHandle() : m_Index(INVALID_EHANDLE_INDEX) {}
    explicit CBaseHandle(uint32_t nIndex) : m_Index(nIndex) {}
    CBaseHandle(const CBaseHandle& other) = default;
    // user-written copy assignment (public SDK basehandle.h): value structs that start with a handle are copied
    // member by member (schema class ops server.dll:0x427090 Relationship_t op 1: five dword moves, no block copy)
    CBaseHandle& operator=(const CBaseHandle& other) { m_Index = other.m_Index; return *this; }

    const CBaseHandle& Set(const CEntityInstance* pEntity); // public SDK basehandle.h; body in entity_handle_assign.h

    bool IsValid() const { return m_Index != INVALID_EHANDLE_INDEX; }
    uint32_t GetEntryIndex() const { return m_Index & ENT_ENTRY_MASK; }
    uint32_t GetSerialNumber() const { return m_Index >> NUM_SERIAL_NUM_SHIFT_BITS; }

    // Verified under --toolset 14.0 (server.dll:0x391770 CDAC_Modifier_Hobgen_HotRod::OnCreated):
    // Note: 14.0 starts derived classes at base padded size (e.g. 0x210 for CBaseEntity, not 0x20c).
    CBaseEntity* Get() const {
        uint32_t h = m_Index;
        // two tests: a caller that has already tested for -1 compares with -2 alone (client.dll:0x1e28f0); guess: the meaning of -2
        if (h == 0xFFFFFFFFu || h == 0xFFFFFFFEu) return nullptr;
        uint32_t idx = h & ENT_ENTRY_MASK;
        CEntityIdentity* p = g_pEntityList->GetIdentity(idx);
        if (p && p->m_EHandle == h) return p->m_pInstance;
        return nullptr;
    }

    uint32_t m_Index;
};
static_assert(sizeof(CBaseHandle) == 0x04, "CBaseHandle size mismatch");

using CEntityHandle = CBaseHandle;

template <typename T>
class CHandle : public CBaseHandle {
public:
    CHandle() : CBaseHandle() {}
    explicit CHandle(const CBaseHandle& h) : CBaseHandle(h) {}

    // public SDK ehandle.h; bodies in entity_handle_assign.h
    void Set(const T* pVal);
    CHandle& operator=(const T* pVal);
};
static_assert(sizeof(CHandle<void>) == 0x04, "CHandle size mismatch");
