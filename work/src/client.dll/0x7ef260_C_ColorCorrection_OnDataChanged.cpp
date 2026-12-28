// src: RTTI (.?AVC_ColorCorrection@@ in client.dll:0x7ef260, 458 B, 7 chunks);
//      public Source SDK 2013 game/client/c_colorcorrection.cpp C_ColorCorrection::OnDataChanged;
//      imp:tier0.dll!_V_StripExtension, str "%s_%d", g_pColorCorrectionMgr (0x111bc80), g_ColorCorrections (0x115c208),
//      V_sprintf_safe (0x2d26a0), ColorCorr_BaseOnDataChanged (0x7ca2b0).
#include "source2/client_color_correction.h"
#include "source2/client_color_correction_volume.h"

extern "C" __declspec(dllimport) void _V_StripExtension(const char* in, char* out, int outSize); // src: imp:tier0.dll!_V_StripExtension

// client.dll:0x7ef260 (458 B, 7 chunks: 0x7ef260, 0x7ef291, 0x7ef327, 0x7ef34b, 0x7ef3d9, 0x7ef411, 0x7ef420)
void C_ColorCorrection::OnDataChanged(int32_t updateType) {
    ColorCorr_BaseOnDataChanged(this, updateType);

    if (updateType == 0 && m_CCHandle == 0) {
        char name[260];
        char filename[260];
        _V_StripExtension(m_netlookupFilename, filename, sizeof(filename));
        int32_t nEntIdx;
        QueryEntityIndex(&nEntIdx);
        V_sprintf_safe(name, "%s_%d", filename, nEntIdx);

        const char* pLookup = m_netlookupFilename;
        if (!pLookup) {
            pLookup = name;
        }
        uint64_t hCC = 0;
        if (g_pColorCorrectionMgr) {
            hCC = g_pColorCorrectionMgr->AddColorCorrection(name, pLookup);
        }
        if (hCC != 0) {
            g_ColorCorrections.AddToTail(this);
        }
        m_CCHandle = hCC;
    }
}
