// src: RTTI .?AVCLight@@ slot 114; Source SDK game/server/lights.cpp CLight::Use, TurnOn, TurnOff and baseentity.cpp
//      CBaseEntity::ShouldToggle.
#include "source2/server_light.h"
#include "source2/interfaces/ivengineserver2.h"
#include "include/networkvar_plain_member.h"

NETWORK_VAR_CHANGER(CBaseEntity, m_spawnflags)

enum USE_TYPE { USE_OFF = 0, USE_ON = 1, USE_SET = 2, USE_TOGGLE = 3 }; // public Source SDK baseentity_shared.h

inline bool ShouldToggle(int useType, int currentState) {
    if (useType != USE_TOGGLE && useType != USE_SET) {
        if ((currentState && useType == USE_ON) || (!currentState && useType == USE_OFF))
            return false;
    }
    return true;
}

// Turn the light on
inline void TurnOn(CLight* pLight) {
    if (pLight->m_iszPattern.m_pString)
        engine->LightStyle(pLight->m_iStyle, pLight->m_iszPattern.m_pString);
    else
        engine->LightStyle(pLight->m_iStyle, "m");
    SetNetworkVar<CBaseEntity_NetworkVar_m_spawnflags>(pLight->m_spawnflags, pLight->m_spawnflags & ~SF_LIGHT_START_OFF);
}

// Turn the light off
inline void TurnOff(CLight* pLight) {
    engine->LightStyle(pLight->m_iStyle, "a");
    SetNetworkVar<CBaseEntity_NetworkVar_m_spawnflags>(pLight->m_spawnflags, pLight->m_spawnflags | SF_LIGHT_START_OFF);
}

// server.dll:0x875ed0 (196 B)
void CLight::Use(CBaseEntity* pActivator, CBaseEntity* pCaller, int useType, float value) {
    if (m_iStyle >= 32) {
        if (!ShouldToggle(useType, !(m_spawnflags & SF_LIGHT_START_OFF)))
            return;
        if (m_spawnflags & SF_LIGHT_START_OFF)
            TurnOn(this);
        else
            TurnOff(this);
    }
}
