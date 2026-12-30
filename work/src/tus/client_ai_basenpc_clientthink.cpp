// src: RTTI (.?AVC_AI_BaseNPC@@, vtable client.dll:0xe64118 slot 126 = C_BaseEntity::ClientThink)
//      schema (C_AI_BaseNPC::m_bPoweredRagdoll +0xc09, m_hServerRagdoll +0xc04)
//      client.dll:0x7bef90 (310 B, 3 chunks)
// Build scope: /GL LTCG group — g_pClientGlobalVars (client.dll:0x105fa28) is a module-internal global whose
// address is not taken, allowing LTCG to hoist its load ahead of m_pBoneTransformOverride assignment.
// Canonical recipe: game area (14.29.30148 --profile valve /GL -- /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include).

#include "source2/client_ai_basenpc.h"
#include "source2/client_entity_handle_lookup.h"
#include "source2/client_modelstate_helpers.h"

static inline void SetEntitySimulationTime(C_BaseEntity* pEntity, float flSimTime) {
    if (g_pClientGlobalVars && g_pClientGlobalVars->m_nMaxClients == 1 && pEntity->m_bSimulatedEveryTick) {
        flSimTime = 0.0f;
    }
    if (flSimTime != pEntity->m_flSimulationTime) {
        pEntity->m_flSimulationTime = flSimTime;
    }
    ClientEntity_AddToInterpolationList(pEntity, 1);
}

// client.dll:0x7bef90 (310 B)
void C_AI_BaseNPC::ClientThink() {
    if (m_bPoweredRagdoll) {
        if (ClientEntityFromHandle(static_cast<const CEntityHandle&>(m_hServerRagdoll))) {
            CSkeletonInstance* pSkeleton = static_cast<CSkeletonInstance*>(m_pGameSceneNode->GetSkeletonForAnim());
            IBoneTransformOverride* pOverride = this;
            if (pSkeleton->m_pBoneTransformOverride != pOverride) {
                pSkeleton->m_pBoneTransformOverride = pOverride;
                SetEntitySimulationTime(static_cast<C_BaseEntity*>(pSkeleton->m_pOwner), ReadClientCurTime());
                pSkeleton->InvalidateRecursive(0x80);
            }
        }
    } else {
        UpdateTempRagdollTransition();
    }
}
