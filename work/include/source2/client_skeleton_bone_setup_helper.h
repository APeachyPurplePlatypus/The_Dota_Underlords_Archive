#pragma once
// src: RTTI (.?AVCSkeletonBoneSetupHelperSequenceSetup@@ in client.dll:0x764d70)
// Canonical Source 2 CSkeletonBoneSetupHelperSequenceSetup header (standalone, 0 overlap with frozen headers).

#include <stddef.h>
#include <stdint.h>

struct CSkeletonSeqLayerListA {
    int32_t m_nCount;          // +0x00
    uint8_t m_Opaque04[0x14];  // +0x04..+0x18 // RULE-EXCEPTION: filler-member, opaque CUtlVector memory fields (sizeof 0x18)

    void InsertAt(int32_t nIndex, int32_t nSeq, const void* pParams); // src: client.dll:0x780520
};
static_assert(sizeof(CSkeletonSeqLayerListA) == 0x18, "CSkeletonSeqLayerListA size");

struct CSkeletonSeqLayerListB {
    int32_t m_nCount;          // +0x00
    uint8_t m_Opaque04[0x14];  // +0x04..+0x18 // RULE-EXCEPTION: filler-member, opaque CUtlVector memory fields (sizeof 0x18)

    void InsertAt(int32_t nIndex, int32_t nMask, const void* pExtra); // src: client.dll:0x780330
};
static_assert(sizeof(CSkeletonSeqLayerListB) == 0x18, "CSkeletonSeqLayerListB size");

struct CSkeletonBoneSetupOwner {
    uint8_t m_Opaque00[0x40];      // +0x00..+0x40 // RULE-EXCEPTION: filler-member, opaque skeleton setup prefix before sequence lists (+0x40)
    CSkeletonSeqLayerListA m_ListA; // +0x40
    CSkeletonSeqLayerListB m_ListB; // +0x58
};
static_assert(offsetof(CSkeletonBoneSetupOwner, m_ListA) == 0x40, "m_ListA");
static_assert(offsetof(CSkeletonBoneSetupOwner, m_ListB) == 0x58, "m_ListB");

class CSkeletonBoneSetupHelperSequenceSetup {
public:
    virtual ~CSkeletonBoneSetupHelperSequenceSetup() {}
    CSkeletonBoneSetupOwner* m_pOwner; // +0x08

    void AddSequence(int32_t nUnused, int32_t nSeq, const void* pParams, int32_t nMask, const void* pExtra); // src: client.dll:0x764d70
};
static_assert(offsetof(CSkeletonBoneSetupHelperSequenceSetup, m_pOwner) == 0x08, "m_pOwner");
