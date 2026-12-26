// src: RTTI (.?AVC_Func_LOD@@ in client.dll:0x7f85a0)
// Reconstructed C_Func_LOD methods: OnDataChanged.

#include "../../include/source2/client_func_lod.h"

void C_Func_LOD::OnDataChanged(int32_t nUpdateType) {
    FuncLod_BaseOnDataChanged(this, nUpdateType);
    m_pClientAlphaProperty->SetRenderFX(
        static_cast<uint8_t>(m_nRenderFX),
        static_cast<uint8_t>(m_nRenderMode),
        3.4028234663852886e+38f,
        0.0f);
    {
        IClientAlphaProperty* pAlpha = m_pClientAlphaProperty;
        EntIndex_t nIdx = GetEntityIndex();
        pAlpha->SetEntityIndex(static_cast<uint32_t>(nIdx.m_nValue));
    }
    m_pClientAlphaProperty->SetDistanceFade(m_flFadeScale, m_fadeMinDist, m_fadeMaxDist);
    if (!(m_flShadowStrength <= -1.0f)) {
        if ((static_cast<uint8_t>(m_nSceneObjectOverrideFlags) & 1u) == 0) {
            m_nSceneObjectOverrideFlags = static_cast<int8_t>(static_cast<uint8_t>(m_nSceneObjectOverrideFlags) | 1u);
        }
    }
    m_pClientAlphaProperty->SetDistanceFade(
        1.0f,
        static_cast<float>(static_cast<uint32_t>(m_nDisappearMinDist)),
        static_cast<float>(static_cast<uint32_t>(m_nDisappearMaxDist)));
}
