#pragma once
// src: RTTI (.?AVCFilterMassGreater@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CFilterMassGreater 0x4a0 [1 field], base CBaseFilter 0x498);
//      reads server_filter_multiple.h read-only.
// Standalone Source 2 server CFilterMassGreater header.

#include <stddef.h>
#include <stdint.h>

#include "server_filter_multiple.h"

namespace FilterMassDetail {

class IPhysicsObjectMass {
public:
    virtual void Pm00(); virtual void Pm01(); virtual void Pm02(); virtual void Pm03();
    virtual void Pm04(); virtual void Pm05(); virtual void Pm06(); virtual void Pm07();
    virtual void Pm08(); virtual void Pm09(); virtual void Pm10(); virtual void Pm11();
    virtual void Pm12(); virtual void Pm13(); virtual void Pm14(); virtual void Pm15();
    virtual void Pm16(); virtual void Pm17(); virtual void Pm18(); virtual void Pm19();
    virtual void Pm20(); virtual void Pm21(); virtual void Pm22(); virtual void Pm23();
    virtual void Pm24(); virtual void Pm25(); virtual void Pm26();
    virtual float GetMass(); // slot 27 (+0xd8)
};

class IPhysicsAggregateMass {
public:
    virtual void Pa00(); virtual void Pa01(); virtual void Pa02(); virtual void Pa03();
    virtual void Pa04(); virtual void Pa05(); virtual void Pa06(); virtual void Pa07();
    virtual void Pa08(); virtual void Pa09(); virtual void Pa10(); virtual void Pa11();
    virtual int32_t GetBodyCount();                  // slot 12 (+0x60)
    virtual void Pa13();
    virtual IPhysicsObjectMass* GetBody(int32_t i);  // slot 14 (+0x70)
};

class CPhysModelStateMass {
public:
    virtual ~CPhysModelStateMass();
    void* m_pBoneCache08;
    void* m_pBoneCache10;
    void* m_pBoneCache18;
    void* m_pBoneCache20;
    void* m_pBoneCache28;
    void* m_pBoneCache30;
    void* m_pBoneCache38;
    void* m_pBoneCache40;
    void* m_pBoneCache48;
    void* m_pBoneCache50;
    void* m_pBoneCache58;
    void* m_pBoneCache60;
    void* m_pBoneCache68;
    void* m_pBoneCache70;
    void* m_pBoneCache78;
    void* m_pBoneCache80;
    void* m_pBoneCache88;
    void* m_pBoneCache90;
    void* m_pBoneCache98;
    void* m_hModel;
    CUtlSymbolLarge m_ModelName;
    void* m_pClothStateB0;
    void* m_pClothStateB8;
    void* m_pClothStateC0;
    void* m_pClothStateC8;
    void* m_pClothStateD0;
    void* m_pClothStateD8;
    IPhysicsAggregateMass* m_pAggregate; // +0xe0 (CSkeletonInstance+0x250)
};
static_assert(offsetof(CPhysModelStateMass, m_pAggregate) == 0xe0, "CPhysModelStateMass::m_pAggregate");

class CPhysSkeletonNodeMass : public CGameSceneNode {
public:
    uint64_t m_nSkeletonHierarchyFlags0;  // +0x160
    uint64_t m_nSkeletonHierarchyFlags1;  // +0x168
    CPhysModelStateMass m_modelState;     // +0x170
};
static_assert(offsetof(CPhysSkeletonNodeMass, m_modelState) == 0x170, "CPhysSkeletonNodeMass::m_modelState");

// forceinline: CBaseEntity::VPhysicsGetObject()
__forceinline IPhysicsObjectMass* GetEntityPhysicsObject(CBaseEntity* pEntity) {
    if (!pEntity->m_CBodyComponent) {
        return nullptr;
    }
    CPhysSkeletonNodeMass* pNode =
        static_cast<CPhysSkeletonNodeMass*>(pEntity->m_CBodyComponent->m_pSceneNode->GetSkeletonForAnim());
    if (!pNode) {
        return nullptr;
    }
    IPhysicsAggregateMass* pAgg = pNode->m_modelState.m_pAggregate;
    if (!pAgg || pAgg->GetBodyCount() <= 0) {
        return nullptr;
    }
    return pAgg->GetBody(0);
}

} // namespace FilterMassDetail

// ---- CFilterMassGreater (schema server.dll.json: sizeof 0x4a0, 1 field, base CBaseFilter 0x498) ----
class CFilterMassGreater : public CBaseFilter {
public:
    bool PassesFilterImpl(CBaseEntity* pCaller, CBaseEntity* pEntity) override; // server.dll:0x839150 (218 B)

    float m_fFilterMass;      // +0x498
    uint32_t m_nReserved49c;  // +0x49c
};
static_assert(offsetof(CFilterMassGreater, m_fFilterMass) == 0x498, "CFilterMassGreater::m_fFilterMass");
static_assert(sizeof(CFilterMassGreater) == 0x4a0, "CFilterMassGreater size");
