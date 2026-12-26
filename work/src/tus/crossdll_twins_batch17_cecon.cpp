// Cross-DLL reloc-aware twins batch 17 - CEcon game domain (gem-w2 r10)
// Canonical recipe: game (14.29.30148, valve profile, flags: /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include)
// Zero shared header edits.
//
// Groups:
//   1. client.dll:0x933f40 / server.dll:0x9c8800  (261 B x 2 = 522 B) schema item def search
//   2. client.dll:0x8e6a30 / server.dll:0x99a480  (186 B x 2 = 372 B) schema name lookup

#include <stddef.h>
#include <stdint.h>

extern "C" __declspec(dllimport) int V_stricmp_fast(const char* pStr1, const char* pStr2);

class CEconItemDef {
public:
    virtual uint16_t GetCategory() const = 0;
};

struct SchemaNameNode_t {
    int32_t m_Left;        // +0x00
    int32_t m_Right;       // +0x04
    int32_t m_Parent;      // +0x08
    int32_t m_Tag;         // +0x0C
    uint64_t m_Key;        // +0x10
    int32_t m_nId;         // +0x18
    int32_t m_nAlign1C;    // +0x1C
    const char* m_pszName; // +0x20
    uint8_t m_Rest[0x10];  // +0x28..0x38
};
static_assert(sizeof(SchemaNameNode_t) == 0x38, "SchemaNameNode_t size");
static_assert(offsetof(SchemaNameNode_t, m_nId) == 0x18, "m_nId offset");
static_assert(offsetof(SchemaNameNode_t, m_pszName) == 0x20, "m_pszName offset");

struct SchemaDefNode_t {
    int32_t m_Left;       // +0x00
    int32_t m_Right;      // +0x04
    int32_t m_Parent;     // +0x08
    int32_t m_Tag;        // +0x0C
    int32_t m_Key;        // +0x10
    int32_t m_nAlign14;   // +0x14
    uint8_t m_Elem[0x60]; // +0x18..0x78
};
static_assert(sizeof(SchemaDefNode_t) == 0x78, "SchemaDefNode_t size");
static_assert(offsetof(SchemaDefNode_t, m_Key) == 0x10, "m_Key offset");
static_assert(offsetof(SchemaDefNode_t, m_Elem) == 0x18, "m_Elem offset");

template <typename NodeT, typename KeyT>
struct EconRBTree_t {
    NodeT* m_pElements;     // +0x00
    int32_t m_nAllocCount;  // +0x08
    int32_t m_nGrowSize;    // +0x0C
    int32_t m_Root;         // +0x10
    int32_t m_NumElements;  // +0x14
    int32_t m_FirstFree;    // +0x18
    int32_t m_LastAlloc;    // +0x1C

    int Find(KeyT key) const {
        int i = m_Root;
        while (i != -1) {
            if (key < m_pElements[i].m_Key) {
                i = m_pElements[i].m_Left;
            } else if (key > m_pElements[i].m_Key) {
                i = m_pElements[i].m_Right;
            } else {
                break;
            }
        }
        return i;
    }

    bool IsValidIndex(int i) const {
        if (i < 0 || i >= m_nAllocCount || i > m_LastAlloc) {
            return false;
        }
        return m_pElements[i].m_Left != i;
    }

    const uint8_t* GetElemOrNull(int i) const {
        return IsValidIndex(i) ? m_pElements[i].m_Elem : nullptr;
    }
};

struct CEconItemSchemaMin {
    uint8_t m_Reserved00[0xE8];
    EconRBTree_t<SchemaNameNode_t, uint64_t> m_NameTree; // +0xE8
    uint8_t m_Reserved108[0xA0];
    EconRBTree_t<SchemaDefNode_t, int32_t> m_DefTree;    // +0x1A8
};
static_assert(offsetof(CEconItemSchemaMin, m_NameTree) == 0xE8, "m_NameTree offset");
static_assert(offsetof(CEconItemSchemaMin, m_NameTree.m_nAllocCount) == 0xF0, "m_nAllocCount offset");
static_assert(offsetof(CEconItemSchemaMin, m_NameTree.m_LastAlloc) == 0x104, "m_LastAlloc offset");
static_assert(offsetof(CEconItemSchemaMin, m_DefTree) == 0x1A8, "m_DefTree offset");
static_assert(offsetof(CEconItemSchemaMin, m_DefTree.m_nAllocCount) == 0x1B0, "m_DefTree alloc offset");
static_assert(offsetof(CEconItemSchemaMin, m_DefTree.m_Root) == 0x1B8, "m_DefTree root offset");
static_assert(offsetof(CEconItemSchemaMin, m_DefTree.m_LastAlloc) == 0x1C4, "m_DefTree last offset");

extern CEconItemSchemaMin* GetEconItemSchema();

// src: guess - schema lookup by case-insensitive name (client.dll:0x8e6a30 / server.dll:0x99a480)
int FindSchemaIdByName(const char* pszName) {
    CEconItemSchemaMin* pSchema = GetEconItemSchema();
    for (int i = 0; i < pSchema->m_NameTree.m_nAllocCount; ++i) {
        if (pSchema->m_NameTree.IsValidIndex(i)) {
            const char* pszItemName = pSchema->m_NameTree.m_pElements[i].m_pszName;
            const char* pszTarget = pszItemName ? pszItemName : "unknown";
            if (!V_stricmp_fast(pszName, pszTarget)) {
                const int32_t* pId = &pSchema->m_NameTree.m_pElements[i].m_nId;
                return pId ? *pId : -1;
            }
        }
    }
    return -1;
}

struct LoadoutEntry_t {
    uint8_t m_Reserved00[0x12];
    uint16_t m_unDefIndex; // +0x12
    uint8_t m_Reserved14[0x04];
};
static_assert(sizeof(LoadoutEntry_t) == 0x18, "LoadoutEntry_t size");
static_assert(offsetof(LoadoutEntry_t, m_unDefIndex) == 0x12, "m_unDefIndex offset");

struct LoadoutList_t {
    uint8_t m_Reserved00[0x08];
    int32_t m_nCount;          // +0x08
    int32_t m_nAlloc;          // +0x0C
    LoadoutEntry_t* m_pItems;  // +0x10

    // src: guess - find first item entry matching category (client.dll:0x933f40 / server.dll:0x9c8800)
    LoadoutEntry_t* FindByCategory(int nCategory) const;
};
static_assert(offsetof(LoadoutList_t, m_nCount) == 0x08, "m_nCount offset");
static_assert(offsetof(LoadoutList_t, m_pItems) == 0x10, "m_pItems offset");

LoadoutEntry_t* LoadoutList_t::FindByCategory(int nCategory) const {
    int nCount = m_nCount;
    for (int i = 0; i < nCount; ++i) {
        LoadoutEntry_t* pItem = &m_pItems[i];
        CEconItemSchemaMin* pSchema = GetEconItemSchema();
        int idx = pSchema->m_DefTree.Find(pItem->m_unDefIndex);
        const CEconItemDef* pDef = reinterpret_cast<const CEconItemDef*>(pSchema->m_DefTree.GetElemOrNull(idx));
        if (pDef->GetCategory() == nCategory) {
            return &m_pItems[i];
        }
    }
    return nullptr;
}
