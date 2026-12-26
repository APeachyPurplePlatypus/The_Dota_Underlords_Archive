// src: guess - zeroes 8-byte output struct unless owner body skeleton model flag is set (client.dll:0x2626e0, 68 B)

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>
#include <string.h>

struct CModelData_2626e0 {
    uint8_t m_Opaque00[0xe4]; // +0x00..+0xe4 // RULE-EXCEPTION: filler-member, opaque model header
    uint8_t m_bFlag;          // +0xe4
};
static_assert(offsetof(CModelData_2626e0, m_bFlag) == 0xe4, "m_bFlag offset");

struct CSkeletonInst_2626e0 {
    uint8_t m_Opaque00[0x3c0];   // +0x00..+0x3c0 // RULE-EXCEPTION: filler-member, opaque skeleton prefix
    CModelData_2626e0* m_pModel; // +0x3c0
};
static_assert(offsetof(CSkeletonInst_2626e0, m_pModel) == 0x3c0, "m_pModel offset");

class CBodyComp_2626e0 {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual CSkeletonInst_2626e0* GetSkeletonInstance(); // slot 8 (+0x40)
};

struct COwnerEnt_2626e0 {
    uint8_t m_Opaque00[0x288];         // +0x00..+0x288 // RULE-EXCEPTION: filler-member, opaque entity prefix
    CBodyComp_2626e0* m_CBodyComponent; // +0x288
};
static_assert(offsetof(COwnerEnt_2626e0, m_CBodyComponent) == 0x288, "m_CBodyComponent offset");

struct OutputSlot_2626e0 {
    uint32_t m_nLow;
    uint32_t m_nHigh;
};
static_assert(sizeof(OutputSlot_2626e0) == 8, "OutputSlot_2626e0 size");

class CAnimCheck_2626e0 {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38();
    virtual COwnerEnt_2626e0* GetOwner(); // slot 39 (+0x138)

    void FilterByModelFlag(void* pArg1, void* pArg2, OutputSlot_2626e0* pOut);
};

void CAnimCheck_2626e0::FilterByModelFlag(void* pArg1, void* pArg2, OutputSlot_2626e0* pOut) {
    (void)pArg1;
    (void)pArg2;
    COwnerEnt_2626e0* pOwner = GetOwner();
    if (!pOwner) {
        memset(pOut, 0, sizeof(*pOut));
        return;
    }
    CSkeletonInst_2626e0* pSkel = pOwner->m_CBodyComponent->GetSkeletonInstance();
    CModelData_2626e0* pModel = pSkel ? pSkel->m_pModel : nullptr;
    if (!pModel->m_bFlag) {
        memset(pOut, 0, sizeof(*pOut));
    }
}
