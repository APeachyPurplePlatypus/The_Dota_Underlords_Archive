// src: schema (work/schemas/client.dll.json: C_EnvVolumetricFogController 0x558, base C_BaseEntity 0x4d8);
//      verified against client.dll:0x288740 (4ch 179 B) & 0x288670 (3ch 194 B) via /GL + /LTCG.
// Canonical recipe: 14.29.30037 --profile valve -- /GL /d2OptimizeMagicStatics- /fp:fast /Iwork/include.

#include "source2/game_volumetric_fog_p27.h"

template <class T>
static inline void SetNetVarIfChanged(T& dst, const T& val) {
    if (dst != val) {
        dst = val;
    }
}

// 1. C_EnvVolumetricFogControllerOps::InputEnable (client.dll:0x288740, 4ch 179 B)
void C_EnvVolumetricFogControllerOps::InputEnable() {
    SetEffects(m_fEffects & ~kEffectNoDraw);
    OnShadowEffectChanged();
    if (!m_bActive) {
        SetNetVarIfChanged(m_flStartScatterTime, ReadClientCurTime());
        SetNetVarIfChanged(m_flStartScattering, 0.0f);
    }
    SetNetVarIfChanged(m_bActive, true);
}

// 2. C_EnvVolumetricFogControllerOps::InputDisable (client.dll:0x288670, 3ch 194 B)
void C_EnvVolumetricFogControllerOps::InputDisable() {
    SetEffects(m_fEffects | kEffectNoDraw);
    if ((m_fEffects & kEffectNoInterp) != 0) {
        SetEntityNextClientThink(this, 0, nullptr);
    }
    OnShadowEffectChanged();
    if (m_bActive) {
        SetNetVarIfChanged(m_flStartScattering, m_flScattering);
        SetNetVarIfChanged(m_flStartScatterTime, ReadClientCurTime());
    }
    SetNetVarIfChanged(m_bActive, false);
}
