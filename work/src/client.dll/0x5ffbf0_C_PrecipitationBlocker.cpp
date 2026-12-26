// src: RTTI (.?AVC_PrecipitationBlocker@@ in client.dll:0x5ffbf0, 0x8bd610)
// Reconstructed C_PrecipitationBlocker methods: ~C_PrecipitationBlocker, OnDataChanged.

#define SOURCE2_NO_GLOBAL_DELETE
#include "../../include/source2/client_precipitation_blocker.h"

#include <float.h>
#include <string.h>

static inline uint32_t QueryPrecipBlockerIndex(C_PrecipitationBlocker* pEnt) {
    int32_t nEntIdx;
    pEnt->QueryEntityIndex(&nEntIdx);
    return static_cast<uint32_t>(nEntIdx);
}

C_PrecipitationBlocker::~C_PrecipitationBlocker() {
    int32_t nFound = -1;
    for (int32_t i = 0; i < g_PrecipitationBlockers.m_Size; ++i) {
        if (g_PrecipitationBlockers.m_pElems[i] == this) {
            nFound = i;
            break;
        }
    }
    if (nFound != -1) {
        int32_t nShift = g_PrecipitationBlockers.m_Size - nFound - 1;
        if (nShift > 0) {
            memmove(
                &g_PrecipitationBlockers.m_pElems[nFound],
                &g_PrecipitationBlockers.m_pElems[nFound + 1],
                static_cast<size_t>(nShift) * sizeof(C_PrecipitationBlocker*));
        }
        --g_PrecipitationBlockers.m_Size;
    }
}

void C_PrecipitationBlocker::OnDataChanged(int32_t nUpdateType) {
    PrecipBlocker_BaseOnDataChanged(this, nUpdateType);

    m_pClientAlphaProperty->SetRenderFX(
        static_cast<uint8_t>(m_nRenderFX),
        static_cast<uint8_t>(m_nRenderMode),
        FLT_MAX,
        0.0f);

    IClientAlphaProperty* pAlpha = m_pClientAlphaProperty;
    pAlpha->SetEntityIndex(QueryPrecipBlockerIndex(this));

    m_pClientAlphaProperty->SetDistanceFade(m_flFadeScale, m_fadeMinDist, m_fadeMaxDist);

    if (!(m_flShadowStrength <= -1.0f)) {
        if ((m_nSceneObjectOverrideFlags & 1) == 0) {
            m_nSceneObjectOverrideFlags |= 1;
        }
    }
}
