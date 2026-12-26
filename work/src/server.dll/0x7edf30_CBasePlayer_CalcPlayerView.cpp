// src: RTTI .?AVCBasePlayer@@ slot 553; public Source SDK player.cpp CalcPlayerView with CalcViewRoll inline.
#include "source2/server_combat_weapon.h"

#define MOVETYPE_NOCLIP 8 // public Source SDK const.h

extern ConVar* sv_rollspeed; // src: server.dll:0x1286748; public Source SDK player_shared.cpp
extern ConVar* sv_rollangle; // src: server.dll:0x12867d8

enum { EFL_DIRTY_ABSVELOCITY = 1 << 12 }; // public Source SDK const.h

// src: public Source SDK CBaseEntity::GetAbsVelocity
inline const Vector& EntityAbsVelocity(CBaseEntity* pEntity) {
    bool bDirty = (pEntity->m_iEFlags & EFL_DIRTY_ABSVELOCITY) != 0;
    if (bDirty)
        pEntity->CalcAbsoluteVelocity();
    return pEntity->m_vecAbsVelocity;
}

inline void CalcViewRoll(CBasePlayer* pPlayer, QAngle& eyeAngles) {
    if (pPlayer->m_MoveType == MOVETYPE_NOCLIP)
        return;
    float rollspeed = sv_rollspeed->m_fValue;
    float rollangle = sv_rollangle->m_fValue;
    float side = pPlayer->CalcRoll(pPlayer->m_pGameSceneNode->GetAbsAngles(), EntityAbsVelocity(pPlayer), rollangle, rollspeed);
    eyeAngles.z += side;
}

// server.dll:0x7edf30 (316 B)
void CBasePlayer::CalcPlayerView(Vector& eyeOrigin, QAngle& eyeAngles, float& fov) {
    eyeOrigin = EyePosition();
    eyeAngles = EyeAngles();

    CalcViewRoll(this, eyeAngles);

    // Apply punch angle
    eyeAngles += m_Local.m_vecPunchAngle;

    // calc current FOV
    fov = GetFOV();
}
