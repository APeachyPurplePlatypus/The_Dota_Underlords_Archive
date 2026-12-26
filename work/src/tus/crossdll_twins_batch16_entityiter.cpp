// Cross-DLL reloc-aware twins batch 16 - EntitySystem iterator (gem-w2 r9)
// Canonical recipe: tier1 (14.29.30148, valve profile, flags: /Ob3 /fp:fast /Iwork/include)
// Zero shared header edits.
//
// Groups:
//   1. client.dll:0xa58330 / server.dll:0xb2a700 (184 B x 2 = 368 B) CEntityIdentityIterator::Next
//   2. client.dll:0xa549f0 / server.dll:0xb26f00 (167 B x 2 = 334 B) CEntityIdentityIterator::First

#include <stddef.h>
#include <stdint.h>

class CEntityIdentityView;

// src: schema (work/schemas/server.dll.json CEntityInstance; +0x20 filter id)
class CEntityInstanceView {
public:
    virtual ~CEntityInstanceView() = default; // +0x00
    const char* m_iszPrivateVScripts;         // +0x08
    CEntityIdentityView* m_pEntity;           // +0x10
    void* m_CScriptComponent;                 // +0x18
    uint32_t m_nFilterID;                     // +0x20
};
static_assert(offsetof(CEntityInstanceView, m_nFilterID) == 0x20, "m_nFilterID offset");

// src: schema (work/schemas/server.dll.json CEntityIdentity, sizeof 0x78)
class CEntityIdentityView {
public:
    CEntityInstanceView* m_pInstance;  // +0x00
    void* m_pClass;                    // +0x08
    uint32_t m_EHandle;                // +0x10
    int32_t m_nameStringableIndex;     // +0x14
    const char* m_name;                // +0x18
    const char* m_designerName;        // +0x20
    uint64_t m_nWorldGroupId;          // +0x28
    uint32_t m_flags;                  // +0x30
    uint32_t m_nFlagsHigh;             // +0x34
    uint32_t m_fDataObjectTypes;       // +0x38
    int32_t m_PathIndex[5];            // +0x3c
    CEntityIdentityView* m_pPrev;      // +0x50
    CEntityIdentityView* m_pNext;      // +0x58
};
static_assert(offsetof(CEntityIdentityView, m_flags) == 0x30, "m_flags offset");
static_assert(offsetof(CEntityIdentityView, m_pNext) == 0x58, "m_pNext offset");

// src: guess - entity iterator filter interface (slot 0 returns bool)
class IEntityIterFilter {
public:
    virtual bool ShouldInclude(CEntityInstanceView* pEntity) = 0;
};

// src: RTTI (CEntitySystem, list heads at +0x218 and +0x430)
class CEntitySystemView {
public:
    void* m_pVTable;                          // +0x000
    void* m_pCurrentManifest;                 // +0x008
    CEntityIdentityView* m_pFirstList[0x41];  // +0x010..+0x218
    CEntityIdentityView* m_pFirstActive;      // +0x218
    CEntityIdentityView* m_pSecondList[0x42]; // +0x220..+0x430
    CEntityIdentityView* m_pFirstSecond;      // +0x430
};
static_assert(offsetof(CEntitySystemView, m_pFirstActive) == 0x218, "m_pFirstActive offset");
static_assert(offsetof(CEntitySystemView, m_pFirstSecond) == 0x430, "m_pFirstSecond offset");

extern CEntitySystemView* g_pEntitySystem;

// src: guess - CEntityIdentityIterator matching client.dll:0xa549f0 / 0xa58330
class CEntityIdentityIterator {
public:
    CEntityIdentityView* m_pCurrent; // +0x00
    IEntityIterFilter* m_pFilter;    // +0x08
    int32_t m_nListIndex;            // +0x10
    uint32_t m_nFilterID;            // +0x14

    static bool IsSkipped(uint32_t nFlags) { return (nFlags & 0x200u) == 0x200u; }

    CEntityInstanceView* Next();
    CEntityInstanceView* First();
};

CEntityInstanceView* CEntityIdentityIterator::Next() {
    if (!g_pEntitySystem) {
        return nullptr;
    }
    if (m_pCurrent) {
        m_pCurrent = m_pCurrent->m_pNext;
    } else {
        m_pCurrent = m_nListIndex == 0 ? g_pEntitySystem->m_pFirstActive : g_pEntitySystem->m_pFirstSecond;
    }
    while (m_pCurrent) {
        bool bOk = true;
        if (m_pFilter) {
            if (IsSkipped(m_pCurrent->m_flags)) {
                bOk = false;
            } else {
                bOk = m_pFilter->ShouldInclude(m_pCurrent->m_pInstance);
            }
        }
        if (bOk) {
            if (!m_nFilterID) {
                break;
            }
            CEntityInstanceView* pEnt = nullptr;
            if (m_pCurrent) {
                pEnt = m_pCurrent->m_pInstance;
            }
            if (m_nFilterID == pEnt->m_nFilterID) {
                break;
            }
        }
        m_pCurrent = m_pCurrent->m_pNext;
    }
    return m_pCurrent ? m_pCurrent->m_pInstance : nullptr;
}

CEntityInstanceView* CEntityIdentityIterator::First() {
    CEntityInstanceView* pResult = nullptr;
    m_pCurrent = nullptr;
    if (g_pEntitySystem) {
        m_pCurrent = m_nListIndex == 0 ? g_pEntitySystem->m_pFirstActive : g_pEntitySystem->m_pFirstSecond;
        while (m_pCurrent) {
            bool bOk = true;
            if (m_pFilter) {
                if (IsSkipped(m_pCurrent->m_flags)) {
                    bOk = false;
                } else {
                    bOk = m_pFilter->ShouldInclude(m_pCurrent->m_pInstance);
                }
            }
            if (bOk) {
                if (!m_nFilterID) {
                    break;
                }
                CEntityInstanceView* pEnt = nullptr;
                if (m_pCurrent) {
                    pEnt = m_pCurrent->m_pInstance;
                }
                if (m_nFilterID == pEnt->m_nFilterID) {
                    break;
                }
            }
            m_pCurrent = m_pCurrent->m_pNext;
        }
        if (m_pCurrent) {
            pResult = m_pCurrent->m_pInstance;
        }
    }
    return pResult;
}
