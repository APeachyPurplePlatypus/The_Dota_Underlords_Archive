// src: RTTI .?AVCBasePlayer@@ slot 177 (+0x588); public Source SDK game/server/player.cpp CBasePlayer::BodyTarget.
#include "source2/server_entities.h"
#include "source2/mathlib/vector_inlines.h"
#include "source2/vstdlib_random.h"

void SceneNode_UpdateWorldSpace(CGameSceneNode* pNode); // src: server.dll:0x0b49a0

inline const Vector& EntityAbsOrigin(CBaseEntity* pEntity) {
    CGameSceneNode* pNode = pEntity->m_pGameSceneNode;
    SceneNode_UpdateWorldSpace(pNode);
    return pNode->m_vecAbsOrigin;
}

// server.dll:0x8ee7b0 (323 B)
Vector CBasePlayer::BodyTarget(const Vector& posSrc, bool bNoisy) {
    if (IsInAVehicle())
        return static_cast<const CBasePlayer*>(this)->GetVehicle()->GetVehicleEnt()->BodyTarget(posSrc, bNoisy);
    if (bNoisy)
        return EntityAbsOrigin(this) + (GetViewOffset() * random->RandomFloat(0.7f, 1.0f));
    return EyePosition();
}
