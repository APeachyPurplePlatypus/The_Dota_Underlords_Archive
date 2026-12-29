// src: RTTI CBasePlayer slot 391 (+0xc38); public Source SDK game/server/player.cpp
//      CBasePlayer::WantsLagCompensationOnEntity
#include "source2/server_entities.h"
#include "source2/server_combat_weapon.h"
#include "source2/tier1/bitvec_fixed.h"
#include "source2/mathlib_types.h"
#include "source2/mathlib_vector_inlines.h"

extern ConVar mp_friendlyfire; // server.dll:0x1285630
extern ConVar sv_maxunlag;     // server.dll:0x128a340

// server.dll:0x8df4a0 (470 B)
bool CBasePlayer::WantsLagCompensationOnEntity(CBaseEntity* pEntity, const CUserCmd* pCmd, const CFixedBitVec<16384>* pEntityTransmitBits) const {
    if (!mp_friendlyfire.GetBool() && pEntity->m_iTeamNum == m_iTeamNum)
        return false;

    if (pEntityTransmitBits) {
        CEntityIndex nEntIndex = pEntity->GetEntityIndex();
        if (!pEntityTransmitBits->Get(nEntIndex.Get()))
            return false;
    }

    const Vector& ourOrigin = m_pGameSceneNode->GetAbsOrigin();
    const Vector& theirOrigin = pEntity->m_pGameSceneNode->GetAbsOrigin();

    float flMaxSpeed = pEntity->IsPlayer() ? ToBasePlayer(pEntity)->m_flMaxspeed : 300.0f;

    Vector diff;
    VectorSubtract(theirOrigin, ourOrigin, diff);
    if (VectorLength(diff) < flMaxSpeed * sv_maxunlag.GetFloat() * 1.5f)
        return true;

    Vector forward;
    AngleVectors(pCmd->viewangles, &forward, nullptr, nullptr);

    VectorSubtract(theirOrigin, ourOrigin, diff);
    VectorNormalize(diff);

    if (DotProduct(forward, diff) < 0.707107f)
        return false;

    return true;
}
