#include "source2/server_entities.h"

// src: guess - mp_falldamage parent pointer, server.dll:0x1282758
extern ConVar mp_falldamage;

// src: RTTI CMultiplayRules slot 67, Source SDK multiplay_gamerules.cpp
float CMultiplayRules::FlPlayerFallDamage(CBasePlayer* pPlayer) {
    switch (static_cast<int>(mp_falldamage.GetFloat())) {
    case 0:
        return 10.0f;
    case 1: {
        const float excess = pPlayer->m_Local.m_flFallVelocity - 580.0f;
        if (pPlayer->m_Local.m_flFallVelocity != excess) {
            pPlayer->m_Local.NetworkStateChanged(offsetof(CPlayerLocalData, m_flFallVelocity), -1, {});
            pPlayer->m_Local.m_flFallVelocity = excess;
        }
        return pPlayer->m_Local.m_flFallVelocity * (100.0f / 888.0f);
    }
    default:
        return 10.0f;
    }
}
