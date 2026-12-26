// src: disasm (server.dll:0x6f4d50, 139 B)
#include <cstdint>

struct CSequenceIndex_6f4d50 {
    int32_t m_nValue;
    CSequenceIndex_6f4d50(int32_t v) : m_nValue(v) {}
    CSequenceIndex_6f4d50(const CSequenceIndex_6f4d50& o) : m_nValue(o.m_nValue) {}
};

struct CSeqTable_6f4d50;

struct CSeqTablePtr_6f4d50 {
    CSeqTable_6f4d50* m_pTable;
    static CSequenceIndex_6f4d50 SelectWeightedSequence(CSeqTable_6f4d50* pTable, int32_t nActivity, const void* pModifiers, int32_t nCount);
};

struct CModelInfo_6f4d50 {
    uint64_t m_aInfoFields[0x42];
    CSeqTablePtr_6f4d50* m_pSeqTablePtr;
};
static_assert(__builtin_offsetof(CModelInfo_6f4d50, m_pSeqTablePtr) == 0x210, "seqtable");

struct CModel_6f4d50 {
    uint64_t m_vptr;
    CModelInfo_6f4d50* m_pInfo;
};
static_assert(__builtin_offsetof(CModel_6f4d50, m_pInfo) == 0x08, "info");

struct CSkeleton_6f4d50 {
    uint64_t m_aSkelFields[0x78];
    CModel_6f4d50* m_pModel;
};
static_assert(__builtin_offsetof(CSkeleton_6f4d50, m_pModel) == 0x3c0, "model");

class IBodyComponent_6f4d50 {
public:
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0;
    virtual void v4() = 0; virtual void v5() = 0; virtual void v6() = 0; virtual void v7() = 0;
    virtual CSkeleton_6f4d50* GetSkeleton() = 0; // +0x40 (slot 8)
};

class CBaseAnimating_6f4d50 {
public:
    uint64_t m_aEntFields[0x34];
    IBodyComponent_6f4d50* m_pBodyComponent;

    CSequenceIndex_6f4d50 SelectActivitySequence(int32_t nActivity, const void* pModifiers, int32_t nCount);
};
static_assert(__builtin_offsetof(CBaseAnimating_6f4d50, m_pBodyComponent) == 0x1a0, "body");

CSequenceIndex_6f4d50 CBaseAnimating_6f4d50::SelectActivitySequence(int32_t nActivity, const void* pModifiers, int32_t nCount) {
    CSkeleton_6f4d50* pSkel = m_pBodyComponent->GetSkeleton();
    CModel_6f4d50* pModel = pSkel ? pSkel->m_pModel : nullptr;
    CSeqTablePtr_6f4d50* pPtr = pModel->m_pInfo->m_pSeqTablePtr;
    if (pPtr && pPtr->m_pTable) {
        return CSeqTablePtr_6f4d50::SelectWeightedSequence(pPtr->m_pTable, nActivity, pModifiers, nCount);
    }
    return CSequenceIndex_6f4d50(-1);
}
