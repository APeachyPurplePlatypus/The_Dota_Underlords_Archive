// src: RTTI (.?AVC_RopeKeyframe@@ in client.dll:0x801b90)
// Reconstructed C_RopeKeyframe methods: OnDataChanged.

#include "../../include/source2/client_rope_keyframe.h"

#include <float.h>

static inline uint32_t QueryRopeEntityIndex(C_RopeKeyframe* pEnt) {
    int32_t nEntIdx;
    pEnt->QueryEntityIndex(&nEntIdx);
    return static_cast<uint32_t>(nEntIdx);
}

void C_RopeKeyframe::OnDataChanged(int32_t nUpdateType) {
    Rope_BaseModelOnDataChanged(this, nUpdateType);

    m_pClientAlphaProperty->SetRenderFX(
        static_cast<uint8_t>(m_nRenderFX),
        static_cast<uint8_t>(m_nRenderMode),
        FLT_MAX,
        0.0f);

    IClientAlphaProperty* pAlpha = m_pClientAlphaProperty;
    pAlpha->SetEntityIndex(QueryRopeEntityIndex(this));

    m_pClientAlphaProperty->SetDistanceFade(m_flFadeScale, m_fadeMinDist, m_fadeMaxDist);

    if (!(m_flShadowStrength <= -1.0f)) {
        if ((m_nSceneObjectOverrideFlags & 1) == 0) {
            m_nSceneObjectOverrideFlags |= 1;
        }
    }

    m_bNewDataThisFrame = 1;
    g_RopeThinkList.SetNextClientThink(GetEntityHandle(), 0, &Rope_ClientThinkThunk, -1293.0f);

    if (nUpdateType == 0) {
        FinishInit();
    }
}
