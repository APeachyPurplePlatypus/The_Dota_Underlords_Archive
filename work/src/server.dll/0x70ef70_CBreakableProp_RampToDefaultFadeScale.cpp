// src: public Source SDK game/server/props.cpp CBreakableProp::RampToDefaultFadeScale; the context token is the hash of "FadeScaleThink".
#define GAME_DLL
#include "source2/networkvar.h"
#include "source2/server_entities.h"
#include "source2/networkvar_plain_member.h"
#include "source2/server_combat_weapon.h"
#include "source2/server_entity_think.h"

NETWORK_VAR_CHANGER_PATH_FIRST(CBaseModelEntity, m_flFadeScale)

static const ThinkContextToken s_pFadeScaleThink(0x3f8c3595); // "FadeScaleThink" (server.dll:0xfb6ee8)

// server.dll:0x70ef70 (348 B)
void CBreakableProp::RampToDefaultFadeScale() {
    SetNetworkVar<CBaseModelEntity_NetworkVar_m_flFadeScale>(m_flFadeScale, GetFadeScale() + gpGlobals->m_flTickInterval * m_flDefaultFadeScale * 0.5f);
    if (GetFadeScale() >= m_flDefaultFadeScale) {
        SetNetworkVar<CBaseModelEntity_NetworkVar_m_flFadeScale>(m_flFadeScale, m_flDefaultFadeScale);
        Entity_SetThink(this, nullptr, CurTime(), s_pFadeScaleThink, nullptr);
    } else {
        Entity_SetThink(this, static_cast<BASEPTR>(&CBreakableProp::RampToDefaultFadeScale), CurTime() + gpGlobals->m_flTickInterval, s_pFadeScaleThink, nullptr);
    }
}
