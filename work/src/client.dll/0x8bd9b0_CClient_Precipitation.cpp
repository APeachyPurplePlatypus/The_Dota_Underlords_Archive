// src: RTTI (.?AVCClient_Precipitation@@ in client.dll:0x8bd9b0)
// Reconstructed CClient_Precipitation methods: OnDataChanged.

#include "../../include/source2/client_precipitation.h"

#include <float.h>

static inline uint32_t QueryPrecipitationEntityIndex(CClient_Precipitation* pEnt) {
    int32_t nEntIdx;
    pEnt->QueryEntityIndex(&nEntIdx);
    return static_cast<uint32_t>(nEntIdx);
}

void CClient_Precipitation::OnDataChanged(int32_t nUpdateType) {
    if (nUpdateType == 0) {
        g_PrecipitationThinkList.SetNextClientThink(GetEntityHandle(), 0, &Precipitation_ClientThinkThunk, -1293.0f);
    }

    m_flDensity = static_cast<float>(static_cast<CClientAlphaPropertyConcrete*>(m_pClientAlphaProperty)->m_nRenderAlpha) * 0.01f;

    Precipitation_BaseOnDataChanged(this, nUpdateType);

    m_pClientAlphaProperty->SetRenderFX(
        static_cast<uint8_t>(m_nRenderFX),
        static_cast<uint8_t>(m_nRenderMode),
        FLT_MAX,
        0.0f);

    IClientAlphaProperty* pAlpha = m_pClientAlphaProperty;
    pAlpha->SetEntityIndex(QueryPrecipitationEntityIndex(this));

    m_pClientAlphaProperty->SetDistanceFade(m_flFadeScale, m_fadeMinDist, m_fadeMaxDist);

    if (!(m_flShadowStrength <= -1.0f)) {
        if ((m_nSceneObjectOverrideFlags & 1) == 0) {
            m_nSceneObjectOverrideFlags |= 1;
        }
    }
}
