// src: RTTI (.?AVCPredictionDiffMgr@@ in host.dll);
//      str `C:\buildworker\dac_rel_win64\build\src\public\tier1\utlrbtree.h`.
// Authentic /GL LTCG unity group (COMMON.md LTCG rules 1-5):
//   - host.dll:0x1ebaa0 (419 B)        CPredictionDiffMgr::ResetEntityEntry
//   - host.dll:0x1ebc50 (651 B, 6 ch)  CPredictionDiffMgr::AddFieldEntry
//   - host.dll:0x1ecbe0 (347 B)        CUtlRBTree<PredDiffEntry_t, int32_t>::Insert(const PredDiffEntry_t&, int nMode = 0)
// Both real CPredictionDiffMgr methods call Insert(key, 0); under /GL + /LTCG, MSVC keeps Insert
// out of line and constant-propagates nMode = 0 (omitting the 3rd arg at both call sites and emitting
// the shipped [r14+rax+4] SIB order).

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>
#include "source2/tier1/utlvector.h"
#include "source2/tier1/utlrbtree.h"
#include "include/utlrbtree_insert_mode.h"

struct PredDiffString_t {
    char* m_pString; // +0x00

    PredDiffString_t() : m_pString(nullptr) {}
    PredDiffString_t(const PredDiffString_t& other) : m_pString(nullptr) {
        Assign(other);
    }
    void Set(const char* pszValue);             // src: host.dll:0x2a1c70
    void Assign(const PredDiffString_t& other); // src: host.dll:0x2a1bb0
    void Purge();                               // src: host.dll:0x2a20e0
    ~PredDiffString_t() {
        if (m_pString) {
            Purge();
        }
    }
};

struct PredDiffField_t {
    PredDiffString_t m_strName; // +0x00
    int32_t m_nFieldData[17];   // +0x08..+0x4b (padded to 0x50)

    PredDiffField_t() {}
    explicit PredDiffField_t(const char* pszName) : m_strName() {
        m_strName.Set(pszName);
    }
};
static_assert(sizeof(PredDiffField_t) == 0x50, "PredDiffField_t size");

struct PredDiffEntry_t {
    int32_t m_nEntityIndex;            // +0x00
    int32_t m_nReserved;               // +0x04
    CUtlVector<PredDiffField_t> m_vec; // +0x08 (0x18 B)
    int32_t m_nFlags20;                // +0x20

    PredDiffEntry_t() : m_nEntityIndex(0), m_vec() {}
    explicit PredDiffEntry_t(int32_t nEntityIndex) : m_nEntityIndex(nEntityIndex), m_vec() {}
};
static_assert(sizeof(PredDiffEntry_t) == 0x28, "PredDiffEntry_t size");

typedef CUtlRBTreeInsertable<PredDiffEntry_t, int32_t> PredDiffTree_t;
static_assert(sizeof(PredDiffTree_t) == 0x30, "PredDiffTree_t size");

struct PredDiffSlot_t {
    PredDiffTree_t m_Trees[2]; // +0x00 (A) and +0x30 (B)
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
    PredDiffSlot_t m_Slots[4]; // +0x28..+0x1a7

    void ResetEntityEntry(int32_t nSlot, bool bUseA, int32_t nEntityIndex);
    void AddFieldEntry(int32_t nSlot, bool bUseA, int32_t nEntityIndex, const char* pszFieldName);
};
static_assert(offsetof(CPredictionDiffMgr, m_Slots) == 0x28, "m_Slots offset");

// host.dll:0x1ebaa0 (419 B)
void CPredictionDiffMgr::ResetEntityEntry(int32_t nSlot, bool bUseA, int32_t nEntityIndex) {
    PredDiffTree_t& map = bUseA ? m_Slots[nSlot].m_Trees[0] : m_Slots[nSlot].m_Trees[1];
    PredDiffEntry_t key(nEntityIndex);
    int32_t idx = map.Find(key);
    if (idx == -1) {
        idx = map.Insert(key, 0);
    }
    map.Element(idx).m_vec.RemoveAll();
}

// host.dll:0x1ebc50 (651 B, 6 chunks)
void CPredictionDiffMgr::AddFieldEntry(int32_t nSlot, bool bUseA, int32_t nEntityIndex, const char* pszFieldName) {
    PredDiffTree_t& map = bUseA ? m_Slots[nSlot].m_Trees[0] : m_Slots[nSlot].m_Trees[1];
    PredDiffEntry_t key(nEntityIndex);
    int32_t idx = map.Find(key);
    if (idx == -1) {
        idx = map.Insert(key, 0);
    }
    PredDiffEntry_t& entry = map.Element(idx);
    entry.m_vec.AddToTail(PredDiffField_t(pszFieldName));
}
