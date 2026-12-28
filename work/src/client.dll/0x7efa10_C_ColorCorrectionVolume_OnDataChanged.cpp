// src: RTTI (.?AVC_ColorCorrectionVolume@@ in client.dll, vtable 0xe72b88: client.dll:0x7efa10 [621 B, 5 chunks]);
//      public Source SDK 2013 game/client/c_colorcorrectionvolume.cpp C_ColorCorrectionVolume::OnDataChanged;
//      imp:tier0.dll!_V_StripExtension, str "%s_%d", g_pColorCorrectionMgr (0x111bc80), g_ColorCorrVolumes (0x115c2b8),
//      CollisionProp_SetSolidParams (0x833180), V_sprintf_safe (0x2d26a0), ColorCorr_BaseOnDataChanged (0x7ca2b0).
// Reconstructed C_ColorCorrectionVolume::OnDataChanged (client.dll:0x7efa10, 621 B coalesced chain).

#include <float.h>

#include "source2/client_collision_attribute_change.h"
#include "source2/client_color_correction_volume.h"

extern "C" __declspec(dllimport) void _V_StripExtension(const char* in, char* out, int outSize); // src: imp:tier0.dll!_V_StripExtension

// client.dll:0x7efa10 (621 B, 5 chunks: 0x7efa10, 0x7efadf, 0x7efb74, 0x7efc4c, 0x7efc72)
void C_ColorCorrectionVolume::OnDataChanged(int32_t updateType) {
    ColorCorr_BaseOnDataChanged(this, updateType);

    m_pClientAlphaProperty->SetRenderFX(
        static_cast<uint8_t>(m_nRenderFX),
        static_cast<uint8_t>(m_nRenderMode),
        FLT_MAX,
        0.0f);

    IClientAlphaProperty* pAlpha = m_pClientAlphaProperty;
    int32_t nEntIdx;
    QueryEntityIndex(&nEntIdx);
    pAlpha->SetEntityIndex(static_cast<uint32_t>(nEntIdx));

    m_pClientAlphaProperty->SetDistanceFade(m_flFadeScale, m_fadeMinDist, m_fadeMaxDist);

    if (!(m_flShadowStrength <= -1.0f)) {
        if ((m_nSceneObjectOverrideFlags & 1) == 0) {
            m_nSceneObjectOverrideFlags |= 1;
        }
    }

    if (updateType == 0 && m_CCHandle == 0) {
        char name[260];
        char filename[260];
        _V_StripExtension(m_lookupFilename, filename, sizeof(filename));
        QueryEntityIndex(&nEntIdx);
        V_sprintf_safe(name, "%s_%d", filename, nEntIdx);

        const char* pLookup = m_lookupFilename;
        if (!pLookup) {
            pLookup = name;
        }
        uint64_t hCC = 0;
        if (g_pColorCorrectionMgr) {
            hCC = g_pColorCorrectionMgr->AddColorCorrection(name, pLookup);
        }
        if (hCC != 0) {
            g_ColorCorrVolumes.m_Volumes.AddToTail(this);
        }
        m_CCHandle = hCC;
        CollisionProp_SetSolidParams(&m_Collision, 3, 2, false);
    }
}
