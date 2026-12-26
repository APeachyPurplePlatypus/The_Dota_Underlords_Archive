// Cross-DLL non-protobuf exact twins batch 12 (gem-w2 r5)
// Verified against server.dll and client.dll with --strict-refs.
// Zero shared header edits; canonical game flags: /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include

#include <algorithm>
#include <stddef.h>
#include <stdint.h>

// ============================================================================
// 1. std::_Pop_heap_hole_by_index<SortEntry24*, SortEntry24, SortEntry24Less>
//    server.dll:0x420340 / client.dll:0x2f61e0 (465 B x 2 = 930 B)
// ============================================================================
// src: guess - 24-byte sortable record keyed by (int32_t m_nPriority, float m_flTieBreak)
struct SortEntry24 {
    int32_t m_nIndex;
    int32_t m_nPriority;
    float m_flTieBreak;
    float m_flValue0;
    float m_flValue1;
    float m_flValue2;

    SortEntry24& operator=(const SortEntry24& o) {
        m_nIndex = o.m_nIndex;
        m_nPriority = o.m_nPriority;
        m_flTieBreak = o.m_flTieBreak;
        m_flValue0 = o.m_flValue0;
        m_flValue1 = o.m_flValue1;
        m_flValue2 = o.m_flValue2;
        return *this;
    }
};
static_assert(sizeof(SortEntry24) == 0x18, "SortEntry24 size");

// src: guess - comparator matching server.dll:0x420340 / client.dll:0x2f61e0
struct SortEntry24Less {
    bool operator()(const SortEntry24& a, const SortEntry24& b) const {
        if (a.m_nPriority != b.m_nPriority) {
            return a.m_nPriority < b.m_nPriority;
        }
        return a.m_flTieBreak < b.m_flTieBreak;
    }
};

// ============================================================================
// 2. std::_Med3_unchecked<EntityIdentityRef**, EntityIdentityHandleLess>
//    server.dll:0x420180 / client.dll:0x2f6020 (441 B x 2 = 882 B)
// ============================================================================
// src: guess - minimal entity handle & identity matching server.dll:0x420180 / client.dll:0x2f6020
struct EntityHandleRef {
    uint32_t m_Index;

    int GetEntryIndex() const {
        if (m_Index == 0xFFFFFFFFu) {
            return 0x7FFF;
        }
        return static_cast<int>(m_Index & 0x7FFFu);
    }

    uint32_t GetSerialNumber() const {
        return m_Index >> 15;
    }

    static EntityHandleRef Make(int nEntry, uint32_t nSerial) {
        EntityHandleRef h;
        h.m_Index = static_cast<uint32_t>(nEntry) | (nSerial << 15);
        return h;
    }
};

// src: schema (CEntityIdentity, sizeof 0x78)
struct EntityIdentityRef {
    void* m_pInstance;            // +0x00
    void* m_pClass;               // +0x08
    EntityHandleRef m_EHandle;    // +0x10
    int32_t m_nameStringableIndex;// +0x14
    const char* m_name;           // +0x18
    const char* m_designerName;   // +0x20
    uint64_t m_nWorldGroupId;     // +0x28
    uint32_t m_flags;             // +0x30
    uint32_t m_nFlagsHigh;        // +0x34
    uint32_t m_fDataObjectTypes;  // +0x38
    int32_t m_PathIndex[5];       // +0x3c
    EntityIdentityRef* m_pPrev;   // +0x50
    EntityIdentityRef* m_pNext;   // +0x58
    EntityIdentityRef* m_pPrevByClass; // +0x60
    EntityIdentityRef* m_pNextByClass; // +0x68
    void* m_pId;                  // +0x70

    EntityHandleRef GetEntityHandle() const {
        int nSerial = static_cast<int>(m_EHandle.GetSerialNumber());
        nSerial -= static_cast<int>(m_flags & 1u);
        return EntityHandleRef::Make(m_EHandle.GetEntryIndex(), static_cast<uint32_t>(nSerial));
    }
};
static_assert(offsetof(EntityIdentityRef, m_EHandle) == 0x10, "m_EHandle offset");
static_assert(offsetof(EntityIdentityRef, m_flags) == 0x30, "m_flags offset");
static_assert(offsetof(EntityIdentityRef, m_pId) == 0x70, "m_pId offset");
static_assert(sizeof(EntityIdentityRef) == 0x78, "EntityIdentityRef size");

// src: guess - comparator matching server.dll:0x420180 / client.dll:0x2f6020
struct EntityIdentityHandleLess {
    bool operator()(const EntityIdentityRef* a, const EntityIdentityRef* b) const {
        return a->GetEntityHandle().GetEntryIndex() < b->GetEntityHandle().GetEntryIndex();
    }
};

// src: guess - anchor instantiating MSVC std::sort helpers for matched cross-DLL twins
void ForceCrossDllTwinsBatch12(SortEntry24* p24, size_t n24, EntityIdentityRef** ppEnt, size_t nEnt) {
    std::sort(p24, p24 + n24, SortEntry24Less{});
    std::sort(ppEnt, ppEnt + nEnt, EntityIdentityHandleLess{});
}
