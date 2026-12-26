// src: public Source SDK game/shared/gamerules.cpp CGameRules::FlPlayerFallDamage; RTTI CDACGameRules vtable slot 67;
//      schema CBasePlayer::m_Local +0xa40, CPlayerLocalData::m_flFallVelocity +0x7c.
#define GAME_DLL
#include "source2/server_dac_gamerules_w20.h"

float CDACGameRules::FlPlayerFallDamage(CBasePlayer* pPlayer) {
    static constexpr float PLAYER_MAX_SAFE_FALL_SPEED = 580.0f;
    static constexpr float DAMAGE_FOR_FALL_SPEED = 100.0f / 888.0f;

    const float flNewFallVelocity = pPlayer->m_Local.m_flFallVelocity - PLAYER_MAX_SAFE_FALL_SPEED;
    if (pPlayer->m_Local.m_flFallVelocity != flNewFallVelocity) {
        pPlayer->m_Local.NetworkStateChanged(offsetof(CPlayerLocalData, m_flFallVelocity), -1, {});
        pPlayer->m_Local.m_flFallVelocity = flNewFallVelocity;
    }
    return pPlayer->m_Local.m_flFallVelocity * DAMAGE_FOR_FALL_SPEED;
}
