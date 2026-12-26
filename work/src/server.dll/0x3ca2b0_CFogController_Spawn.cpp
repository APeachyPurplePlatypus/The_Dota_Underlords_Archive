// src: RTTI CFogController, server.dll slot 7 (Spawn), schema fogparams_t.
#include "include/w164_fog_controller.h"

void CFogController::Spawn(const CEntityKeyValues* pKV) {
    CBaseEntity::Spawn(pKV);
    m_fog.colorPrimaryLerpTo = m_fog.colorPrimary;
    m_fog.colorSecondaryLerpTo = m_fog.colorSecondary;
    m_fog.skyboxFogFactorLerpTo = m_fog.skyboxFogFactor;
}
