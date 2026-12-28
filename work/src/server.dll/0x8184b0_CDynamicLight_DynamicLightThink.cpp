// src: str "DynamicLightThink" (data description server.dll:0x8175c0); public Source SDK game/server/dynamiclight.cpp.
#include "source2/server_dynamic_light.h"
#include "source2/mathlib/vector_inlines.h"
#include "source2/mathlib_vecmat.h"
#include "source2/server_curtime.h"
#include "source2/server_entity_name_search.h"
#include "source2/server_entity_think.h"

// server.dll:0x8184b0 (346 B)
void CDynamicLight::DynamicLightThink() {
    if (!m_target.m_pString)
        return;

    CBaseEntity* pEntity = FindEntityByName(nullptr, m_target, this);
    if (pEntity) {
        Vector vecToTarget = pEntity->m_pGameSceneNode->GetAbsOrigin() - m_pGameSceneNode->GetAbsOrigin();
        QAngle vecAngles;
        VectorAngles(vecToTarget, vecAngles);
        m_pGameSceneNode->SetAbsAngles(vecAngles);
    }

    Entity_SetNextThink(this, CurTime() + 0.1, ThinkContextToken());
}
