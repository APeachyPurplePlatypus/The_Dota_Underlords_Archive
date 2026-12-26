// src: RTTI (.?AVC_PointClientUIHUD@@ in client.dll:0x07d060)
// Reconstructed C_PointClientUIHUD methods: OnDataChanged.

#include "../../include/source2/client_point_client_ui_hud.h"

#include <float.h>

static inline uint32_t QueryClientUIHudEntityIndex(C_PointClientUIHUD* pEnt) {
    int32_t nEntIdx;
    pEnt->QueryEntityIndex(&nEntIdx);
    return static_cast<uint32_t>(nEntIdx);
}

void C_PointClientUIHUD::OnDataChanged(int32_t nUpdateType) {
    ClientUIHud_BaseOnDataChanged(this, nUpdateType);

    m_pClientAlphaProperty->SetRenderFX(
        static_cast<uint8_t>(m_nRenderFX),
        static_cast<uint8_t>(m_nRenderMode),
        FLT_MAX,
        0.0f);

    IClientAlphaProperty* pAlpha = m_pClientAlphaProperty;
    pAlpha->SetEntityIndex(QueryClientUIHudEntityIndex(this));

    m_pClientAlphaProperty->SetDistanceFade(m_flFadeScale, m_fadeMinDist, m_fadeMaxDist);

    if (!(m_flShadowStrength <= -1.0f)) {
        if ((m_nSceneObjectOverrideFlags & 1) == 0) {
            m_nSceneObjectOverrideFlags |= 1;
        }
    }

    g_ClientUIHudThinkList.SetNextClientThink(GetEntityHandle(), 0, &ClientUIHud_ClientThinkThunk, -1293.0f);
    m_bCheckCSSClasses = true;
}
