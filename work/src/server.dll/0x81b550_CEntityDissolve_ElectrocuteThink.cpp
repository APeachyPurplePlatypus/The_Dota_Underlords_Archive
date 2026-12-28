// src: names from the data description of CEntityDissolve (server.dll:0x819d30); public Source SDK game/server/EntityDissolve.cpp
#define GAME_DLL
#include "source2/server_entity_dissolve.h"
#include "source2/collision_property_inlines.h"
#include "source2/game_physics_query.h"
#include "source2/model_state_physics.h"
#include "source2/server_think_context.h"
#include "source2/vstdlib_random.h"

// src: server.dll:0xfb6efc = 0x15840392, the token of "ElectroThinkContext" (SDK: s_pElectroThinkContext)
extern const ThinkContextHash_t s_ElectroThinkContext;

void RandomVector(Vector& v, float minVal, float maxVal); // src: server.dll:0xb8e200

// src: public Source SDK mathlib/vector.h RandomVector, which returns the vector
inline Vector RandomVector(float minVal, float maxVal) {
    Vector v;
    RandomVector(v, minVal, maxVal);
    return v;
}

inline float CurTime() {
    CGlobalVarsBase* pGlobals = gpGlobals;
    if (!pGlobals)
        return 0.0f;
    return pGlobals->GetCurTime();
}

inline CBaseEntity* GetMoveParent(const CBaseEntity* pEntity) {
    CGameSceneNode* pParent = pEntity->m_pGameSceneNode->m_pParent;
    return pParent ? static_cast<CBaseEntity*>(pParent->m_pOwner) : nullptr;
}

// server.dll:0x81b550 (421 B)
void CEntityDissolve::ElectrocuteThink() {
    CRagdollProp* pRagdoll = dynamic_cast<CRagdollProp*>(GetMoveParent(this));
    if (!pRagdoll)
        return;

    IPhysAggregateInstance* pRagdollPhys = VPhysicsGetAggregate(pRagdoll);
    for (int j = 0; j < pRagdollPhys->GetPartCount(); ++j) {
        Vector vecForce;
        vecForce = RandomVector(-2400.0f, 2400.0f);
        pRagdollPhys->GetPart(j)->ApplyForceCenter(vecForce);
    }

    EntitySetThink(this, static_cast<BASEPTR>(&CEntityDissolve::ElectrocuteThink), CurTime() + random->RandomFloat(0.1f, 0.2f), s_ElectroThinkContext,
                   nullptr);
}
