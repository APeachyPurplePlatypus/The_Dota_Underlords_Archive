// src: disasm client.dll:0x5f0250 (302 B, called by C_BaseAnimating::GetRenderBounds 0x5efdf0 when IsRagdoll());
//      guess: name - C_BaseAnimating_GetVPhysicsBounds (computes local physics aggregate AABB relative to aggregate origin, or falls back to AbsOrigin).

#include <stddef.h>
#include <stdint.h>

#include "source2/client_entities.h"
#include "source2/mathlib/vector_inlines.h"

struct AABB_t {
    Vector m_vMinBounds;
    Vector m_vMaxBounds;
};

class IPhysAggregateInstance {
public:
    virtual void PaSlot0(); virtual void PaSlot1(); virtual void PaSlot2(); virtual void PaSlot3();
    virtual void PaSlot4(); virtual void PaSlot5(); virtual void PaSlot6(); virtual void PaSlot7();
    virtual void PaSlot8(); virtual void PaSlot9(); virtual void PaSlot10(); virtual void PaSlot11();
    virtual void PaSlot12(); virtual void PaSlot13(); virtual void PaSlot14(); virtual void PaSlot15();
    virtual void PaSlot16(); virtual void PaSlot17(); virtual void PaSlot18(); virtual void PaSlot19();
    virtual void PaSlot20(); virtual void PaSlot21(); virtual void PaSlot22(); virtual void PaSlot23();
    virtual void PaSlot24(); virtual void PaSlot25(); virtual void PaSlot26(); virtual void PaSlot27();
    virtual void PaSlot28(); virtual void PaSlot29(); virtual void PaSlot30(); virtual void PaSlot31();
    virtual void PaSlot32(); virtual void PaSlot33(); virtual void PaSlot34(); virtual void PaSlot35();
    virtual void PaSlot36(); virtual void PaSlot37(); virtual void PaSlot38(); virtual void PaSlot39();
    virtual void PaSlot40(); virtual void PaSlot41(); virtual void PaSlot42(); virtual void PaSlot43();
    virtual void PaSlot44(); virtual void PaSlot45(); virtual void PaSlot46();
    virtual AABB_t GetWorldBounds();        // slot 47 (+0x178)
    virtual void PaSlot48(); virtual void PaSlot49(); virtual void PaSlot50();
    virtual const Vector& GetOrigin();      // slot 51 (+0x198)
};

static inline IPhysAggregateInstance* VPhysicsGetAggregate(C_BaseEntity* pEntity) {
    if (!pEntity->m_CBodyComponent) {
        return nullptr;
    }
    CSkeletonInstance* pSkeleton = static_cast<CSkeletonInstance*>(
        pEntity->m_CBodyComponent->m_pSceneNode->GetSkeletonForAnim());
    return pSkeleton ? pSkeleton->m_modelState.m_pVPhysicsAggregate : nullptr;
}

void C_BaseAnimating_GetVPhysicsBounds(C_BaseAnimating* pEnt, Vector& mins, Vector& maxs) {
    IPhysAggregateInstance* pAggregate = VPhysicsGetAggregate(pEnt);
    if (pAggregate) {
        AABB_t worldBounds = pAggregate->GetWorldBounds();
        Vector vecOrigin = pAggregate->GetOrigin();
        mins = worldBounds.m_vMinBounds - vecOrigin;
        maxs = worldBounds.m_vMaxBounds - vecOrigin;
        return;
    }
    mins = pEnt->m_pGameSceneNode->GetAbsOrigin();
    maxs = mins;
}
