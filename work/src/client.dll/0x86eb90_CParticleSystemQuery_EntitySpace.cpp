// src: RTTI CParticleSystemQuery (vtable client.dll:0xe92620 slot 16, +0x80; slot 15 is GetEntityTransform 0x86ead0).
// Entity-space conversion of a world point for an entity handle; false when the handle no longer resolves.
// Inline entity-handle lookup, client form (a): work/src/client.dll/include/w193_entity_lookup.h.
// Recipe: game area, 14.29.30037 valve /d2OptimizeMagicStatics- /fp:fast.

#include "include/w193_entity_lookup.h"

// C_BaseEntity method (reads m_pGameSceneNode +0x288): world point -> entity space, origin subtract when the node
// carries no rotation, full inverse transform otherwise.
void FUN_2591e0(C_BaseEntity* pEntity, const Vector& vecWorld, Vector* pOut); // src: client.dll:0x2591e0

class CParticleSystemQuery {
public:
    bool FUN_86eb90(CEntityHandle hEntity, const Vector& vecWorld, Vector* pOut); // vtable slot 16 (+0x80)
};

bool CParticleSystemQuery::FUN_86eb90(CEntityHandle hEntity, const Vector& vecWorld, Vector* pOut)
{
    C_BaseEntity* pEntity = EntityFromHandle(hEntity);
    if (!pEntity)
        return false;
    FUN_2591e0(pEntity, vecWorld, pOut);
    return true;
}
