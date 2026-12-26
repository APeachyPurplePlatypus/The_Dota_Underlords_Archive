#pragma once
// src: RTTI (.?AV?$CSchemaUtlVectorManipulator@V?$CUtlVector@EV?$CUtlMemory@EH@@@@E@@,
//            .?AV?$CSchemaUtlVectorManipulator@V?$CUtlVector@USosEditItemInfo_t@@V?$CUtlMemory@USosEditItemInfo_t@@H@@@@USosEditItemInfo_t@@,
//            .?AV?$CSchemaUtlVectorManipulator@V?$CUtlVector@V?$CUtlVector@V?$CHandle@VCBaseEntity@@@@V?$CUtlMemory@V?$CHandle@VCBaseEntity@@@@H@@@@V?$CUtlMemory@V?$CUtlVector@V?$CHandle@VCBaseEntity@@@@V?$CUtlMemory@V?$CHandle@VCBaseEntity@@@@H@@@@H@@@@V?$CUtlVector@V?$CHandle@VCBaseEntity@@@@V?$CUtlMemory@V?$CHandle@VCBaseEntity@@@@H@@@@@@,
//            .?AV?$CSchemaUtlVectorManipulator@V?$CUtlVector@UDACItemChoiceReward@@V?$CUtlMemory@UDACItemChoiceReward@@H@@@@UDACItemChoiceReward@@);
//      schema (work/schemas/server.dll.json: DACItemChoiceReward, sizeof 0x20, m_nRewardID +0x00, m_vecChoices +0x08);
//      disasm client.dll:0x97e200 (106 B), server.dll:0x6d9810 / client.dll:0x5bbf20 (249 B x2, 5 chunks each),
//             server.dll:0x433e40 (310 B, 5 chunks), server.dll:0x0c25b0 (309 B, 5 chunks).
// Reconstructed Source 2 header: tier1/schema_utlvector_ops.h
// (reads frozen tier0_memalloc.h, tier1/utlvector.h, and sos_edit_item.h read-only).

#include <stddef.h>
#include <stdint.h>
#include <string.h>

#ifndef SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_NEW
#endif
#ifndef SOURCE2_NO_GLOBAL_DELETE
#define SOURCE2_NO_GLOBAL_DELETE
#endif
#include "../tier0_memalloc.h"
#include "utlvector.h"
#include "../sos_edit_item.h"

struct CUtlVectorByteExt : public CUtlVector<uint8_t> {
    void GrowVectorOut(int num);
};

class CSchemaUtlVectorByteOps {
public:
    virtual void SetCount(void* pVec, int nCount); // src: client.dll:0x97e200 (106 B)
};

template <typename Elem>
struct CUtlMemorySchemaOwned {
    Elem* m_pMemory;        // +0x00
    int m_nAllocationCount; // +0x08
    int m_nGrowSize;        // +0x0c

    void Purge() {
        if ((m_nGrowSize & 0xC0000000) == 0) {
            if (m_pMemory) {
                g_pMemAlloc->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }
    ~CUtlMemorySchemaOwned() { Purge(); }
};
static_assert(sizeof(CUtlMemorySchemaOwned<uint32_t>) == 0x10, "CUtlMemorySchemaOwned size");

template <typename Elem>
struct CUtlVectorSchemaOwned {
    int m_Size;                           // +0x00
    CUtlMemorySchemaOwned<Elem> m_Memory; // +0x08

    void Purge() {
        m_Size = 0;
        m_Memory.Purge();
    }
    ~CUtlVectorSchemaOwned() { Purge(); }
};
static_assert(sizeof(CUtlVectorSchemaOwned<uint32_t>) == 0x18, "CUtlVectorSchemaOwned size");

#include "../dac_item_choice_reward.h" // DACItemChoiceReward (schema-typed; was a local declaration with an int32 vector)

template <typename T>
class CSchemaUtlVectorRemoveOps {
public:
    virtual void RemoveMultiple(void* pVec, int elem, int num);
};

template <typename T>
void CSchemaUtlVectorRemoveOps<T>::RemoveMultiple(void* pVec, int elem, int num) {
    CUtlVector<T>* v = static_cast<CUtlVector<T>*>(pVec);
    for (int i = elem + num; --i >= elem; ) {
        v->Element(i).~T();
    }
    int numToMove = v->m_Size - elem - num;
    if ((numToMove > 0) && (num > 0)) {
        memmove(&v->Element(elem), &v->Element(elem + num), numToMove * sizeof(T));
    }
    v->m_Size -= num;
}
