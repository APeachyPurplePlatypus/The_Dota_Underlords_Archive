// src: RTTI CPredictionDiffMgr (host.dll:0x1ebaa0, 419 B) - CPredictionDiffMgr::ResetEntityEntry
#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>
#include "source2/tier0_memalloc_iface.h"

struct PredDiffString_t {
    char* m_pString; // +0x00

    PredDiffString_t() : m_pString(nullptr) {}
    void Purge(); // src: host.dll:0x2a20e0
    ~PredDiffString_t() {
        if (m_pString) {
            Purge();
        }
    }
};

struct PredDiffField_t {
    PredDiffString_t m_strName; // +0x00
    uint64_t m_nFieldData[9];   // +0x08..+0x4f (sizeof 0x50)
};
static_assert(sizeof(PredDiffField_t) == 0x50, "PredDiffField_t size");

template <typename T>
struct PredUtlMemory {
    T* m_pMemory;
    int32_t m_nAllocationCount;
    int32_t m_nGrowSize;

    PredUtlMemory() : m_pMemory(nullptr), m_nAllocationCount(0), m_nGrowSize(0) {}

    bool IsExternallyAllocated() const {
        return (m_nGrowSize & static_cast<int32_t>(0xC0000000u)) != 0;
    }

    void Purge() {
        if (!IsExternallyAllocated()) {
            if (m_pMemory) {
                g_pMemAlloc->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }

    ~PredUtlMemory() {
        Purge();
    }
};

template <typename T>
struct PredUtlVector {
    int32_t m_Size;
    int32_t m_nReserved;
    PredUtlMemory<T> m_Memory;

    PredUtlVector() : m_Size(0), m_Memory() {}

    void RemoveAll() {
        for (int32_t i = m_Size; --i >= 0; ) {
            m_Memory.m_pMemory[i].~T();
        }
        m_Size = 0;
    }

    void Purge() {
        RemoveAll();
        m_Memory.Purge();
    }

    ~PredUtlVector() {
        Purge();
    }
};
static_assert(sizeof(PredUtlVector<PredDiffField_t>) == 0x18, "PredUtlVector size");

struct PredDiffEntry_t {
    int32_t m_nEntityIndex;               // +0x00
    int32_t m_nReserved;                  // +0x04
    PredUtlVector<PredDiffField_t> m_vec; // +0x08 (0x18 B)
    int32_t m_nFlags20;                   // +0x20

    explicit PredDiffEntry_t(int32_t nEntityIndex) : m_nEntityIndex(nEntityIndex), m_vec() {}
};
static_assert(sizeof(PredDiffEntry_t) == 0x28, "PredDiffEntry_t size");

struct PredDiffMapNode_t {
    int32_t m_Left;
    int32_t m_Right;
    int32_t m_Parent;
    int32_t m_Tag;
    PredDiffEntry_t m_Data; // +0x10..+0x37
};
static_assert(sizeof(PredDiffMapNode_t) == 0x38, "PredDiffMapNode_t size");

struct PredDiffRBTree {
    bool (__cdecl *m_LessFunc)(const PredDiffEntry_t&, const PredDiffEntry_t&); // +0x00
    PredDiffMapNode_t* m_pElements; // +0x08
    int32_t m_nAllocCount;          // +0x10
    int32_t m_nGrowSize;            // +0x14
    int32_t m_Root;                 // +0x18
    int32_t m_NumElements;          // +0x1c
    int32_t m_FirstFree;            // +0x20
    int32_t m_nReserved24;          // +0x24
    uint64_t m_nLastAlloc;          // +0x28

    int32_t Find(const PredDiffEntry_t& search) const {
        int32_t i = m_Root;
        while (i != -1) {
            if (m_LessFunc(search, m_pElements[i].m_Data)) {
                i = m_pElements[i].m_Left;
            } else if (m_LessFunc(m_pElements[i].m_Data, search)) {
                i = m_pElements[i].m_Right;
            } else {
                break;
            }
        }
        return i;
    }

    int32_t Insert(const PredDiffEntry_t& insert); // src: host.dll:0x1ecbe0
};
static_assert(sizeof(PredDiffRBTree) == 0x30, "PredDiffRBTree size");

struct PredDiffSlot_t {
    PredDiffRBTree m_Trees[2]; // +0x00 (A) and +0x30 (B)
};
static_assert(sizeof(PredDiffSlot_t) == 0x60, "PredDiffSlot_t size");

class CPredictionDiffMgr {
public:
    virtual ~CPredictionDiffMgr() {}
    // src: guess - base game system header fields before m_Slots (+0x28)
    void* m_pSystemData08;
    int32_t m_nState10;
    int32_t m_nState14;
    void* m_pSystemData18;
    int32_t m_nState20;
    int32_t m_nState24;
    PredDiffSlot_t m_Slots[4]; // +0x28..+0x1a7 (confirmed by dtor 0x1eb8e0)

    void ResetEntityEntry(int32_t nSlot, bool bUseA, int32_t nEntityIndex);
};
static_assert(offsetof(CPredictionDiffMgr, m_Slots) == 0x28, "m_Slots offset");

// src: guess - resets entity diff vector inside CPredictionDiffMgr slot tree
void CPredictionDiffMgr::ResetEntityEntry(int32_t nSlot, bool bUseA, int32_t nEntityIndex) {
    PredDiffRBTree& map = bUseA ? m_Slots[nSlot].m_Trees[0] : m_Slots[nSlot].m_Trees[1];
    PredDiffEntry_t key(nEntityIndex);
    int32_t idx = map.Find(key);
    if (idx == -1) {
        idx = map.Insert(key);
    }
    map.m_pElements[idx].m_Data.m_vec.RemoveAll();
}
