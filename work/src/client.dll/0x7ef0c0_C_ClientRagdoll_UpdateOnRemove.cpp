// src: RTTI C_ClientRagdoll (vtable slot 10, UpdateOnRemove; declared in client_client_ragdoll.h),
//      schema C_BaseEntity m_hEffectEntity (+0x3a4).
// Removes the effect entity with the ragdoll, then the base-class UpdateOnRemove (client.dll:0x5e6330).
// Inline entity-handle lookup, client form (b): work/src/client.dll/include/w193_entity_lookup.h.
// Recipe: game area, 14.29.30037 valve /d2OptimizeMagicStatics- /fp:fast.

#include "include/w193_entity_lookup.h"
#include "../../include/source2/client_client_ragdoll.h"

void C_ClientRagdoll::UpdateOnRemove()
{
    UTIL_Remove(GameEntityFromHandle(m_hEffectEntity));
    BaseUpdateOnRemove();
}
