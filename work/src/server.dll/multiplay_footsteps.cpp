// src: guess - CMultiplayRules slot 125, ladder movement or horizontal speed above 220.
// Entity fields from server.dll schema. The speed threshold is at 0xfb6478.
#include "source2/server_entities.h"
#include "source2/mathlib/vector_inlines.h"

extern ConVar sv_footsteps; // src: guess - parent pointer at server.dll:0x1282908

static float GetHorizontalSpeed(CBasePlayer* pPlayer) {
    constexpr int EFL_DIRTY_ABSVELOCITY = 1 << 12;
    const bool dirty = (pPlayer->m_iEFlags & EFL_DIRTY_ABSVELOCITY) != 0;
    if (dirty)
        pPlayer->CalcAbsoluteVelocity();
    const Vector& velocity = pPlayer->m_vecAbsVelocity;
    return velocity.Length2D();
}

bool CMultiplayRules::PlayFootstepSounds(CBasePlayer* pPlayer) {
    constexpr int MOVETYPE_LADDER = 9;
    if (!sv_footsteps.GetInt())
        return false;
    if (pPlayer->m_MoveType == MOVETYPE_LADDER || GetHorizontalSpeed(pPlayer) > 220.0f)
        return true;
    return false;
}
