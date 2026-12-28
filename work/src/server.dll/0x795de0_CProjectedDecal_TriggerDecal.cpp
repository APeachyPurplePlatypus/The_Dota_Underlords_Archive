// src: public Source SDK 2013 game/server/effects.cpp (CProjectedDecal); data description of CProjectedDecal, server.dll:0x7958b0 (name "TriggerDecal")
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/server_projected_decal.h"
#include "source2/server_entity_think.h"
#include "source2/server_curtime.h"
#include "source2/server_effects.h"

static const float REMOVE_DELAY = 0.1f; // guess: name; the value of the public SDK

// server.dll:0x795de0 (393 B)
void CProjectedDecal::TriggerDecal(CBaseEntity* pActivator, CBaseEntity* pCaller, int useType, float value) {
    CBroadcastRecipientFilter filter;
    const QAngle& angles = m_pGameSceneNode->GetAbsAngles();
    const Vector& position = m_pGameSceneNode->GetAbsOrigin();
    te->ProjectedDecal(filter, 0.0f, &position, &angles, m_flDistance, m_nTexture);

    Entity_SetThink(this, &CBaseEntity::SUB_Remove, 0.0f, ThinkContextToken(), nullptr);
    Entity_SetNextThink(this, CurTime() + REMOVE_DELAY, ThinkContextToken());
}
