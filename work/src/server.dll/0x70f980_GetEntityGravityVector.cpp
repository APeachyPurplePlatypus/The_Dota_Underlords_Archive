// src: schema (CBaseEntity, CGameSceneNode, CSkeletonInstance, CModelState via server_entities.h & model_state_physics.h);
//      disasm (server.dll:0x70f980, 193 B, recursive parent-hierarchy walk + physics body gravity scale * -sv_gravity).
// src: guess - GetEntityGravityVector computes the world-space gravity acceleration vector for an entity (or its move parent).

#include "source2/server_entities.h"
#include "source2/model_state_physics.h"

class IPhysicsBody {
public:
    virtual void PbSlot0(); virtual void PbSlot1(); virtual void PbSlot2(); virtual void PbSlot3();
    virtual void PbSlot4(); virtual void PbSlot5(); virtual void PbSlot6(); virtual void PbSlot7();
    virtual void PbSlot8(); virtual void PbSlot9(); virtual void PbSlot10(); virtual void PbSlot11();
    virtual void PbSlot12(); virtual void PbSlot13(); virtual void PbSlot14(); virtual void PbSlot15();
    virtual void PbSlot16(); virtual void PbSlot17(); virtual void PbSlot18(); virtual void PbSlot19();
    virtual void PbSlot20(); virtual void PbSlot21();
    virtual float GetGravityScale(); // slot 22 (+0xb0); guess: name
};

extern ConVar sv_gravity; // src: server.dll:0x1285e90 (m_pParent @ 0x1285ec8)

static inline float GetEntityGravityScale(CBaseEntity* pEntity) {
    if (pEntity->m_CBodyComponent) {
        CSkeletonInstance* pSkeleton = static_cast<CSkeletonInstance*>(pEntity->m_CBodyComponent->m_pSceneNode->GetSkeletonForAnim());
        if (pSkeleton) {
            IPhysAggregateInstance* pAgg = pSkeleton->m_modelState.m_pVPhysicsAggregate;
            if (pAgg && pAgg->GetPartCount() > 0) {
                IPhysicsBody* pBody = pAgg->GetPart(0);
                if (pBody) {
                    return pBody->GetGravityScale();
                }
            }
        }
    }
    return 1.0f;
}

// src: guess - server.dll:0x70f980 (193 B)
Vector GetEntityGravityVector(CBaseEntity* pEntity) {
    CGameSceneNode* pParent = pEntity->m_pGameSceneNode->m_pParent;
    if (pParent) {
        CBaseEntity* pParentEnt = static_cast<CBaseEntity*>(pParent->m_pOwner);
        if (pParentEnt) {
            return GetEntityGravityVector(pParentEnt);
        }
    }

    float flGravityScale = GetEntityGravityScale(pEntity);
    return Vector(0.0f, 0.0f, -(sv_gravity.GetFloat() * flGravityScale));
}
