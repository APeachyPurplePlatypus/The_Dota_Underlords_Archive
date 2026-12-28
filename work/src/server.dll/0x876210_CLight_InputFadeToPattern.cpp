// src: public Source SDK game/server/lights.cpp CLight::InputFadeToPattern.
#define GAME_DLL
#include "source2/server_light.h"
#include "source2/entity_io.h"
#include "source2/networkvar.h"
#include "source2/server_curtime.h"
#include "source2/server_entity_think.h"
#include "include/networkvar_plain_member.h"

NETWORK_VAR_CHANGER_PATH_FIRST(CBaseEntity, m_spawnflags)

// server.dll:0x876210 (383 B)
void CLight::InputFadeToPattern(inputdata_t& inputdata) {
    m_iCurrentFade = m_iszPattern.String()[0];
    m_iTargetFade = InputValueString(inputdata.value)[0];
    CUtlSymbolLarge iszPattern = AllocPooledString(InputValueString(inputdata.value));
    m_iszPattern = iszPattern;
    Entity_SetThink(this, static_cast<BASEPTR>(&CLight::FadeThink), 0.0f, ThinkContextToken(), nullptr);
    Entity_SetNextThink(this, CurTime(), ThinkContextToken());

    // Light is on if pattern is set
    SetNetworkVar<CBaseEntity_NetworkVar_m_spawnflags>(m_spawnflags, m_spawnflags & ~SF_LIGHT_START_OFF);
}
