// src: str "setting.mat_viewportscale", "setting.recommendedheight", "setting.high_dpi" (client.dll:0x820700)
#include "../../include/source2/tier1/keyvalues.h"
#include "../../include/source2/tier1/convar.h"
#include "../../include/source2/tier0/basetypes.h"
extern "C" __declspec(dllimport) int Plat_GetDefaultMonitorIndex();
extern "C" __declspec(dllimport) float Plat_GetMonitorContentsScale(int nMonitor);

extern ConVar mat_viewportscale; // src: client.dll:0x1179ff0 guess: the variable of the setting


enum { MIN_RENDER_HEIGHT = 600 }; // guess: name

// guess: name; derives the 3D render scale from the recommended height. client.dll:0x820700 (234 B)
void ApplyRecommendedViewportScale(KeyValues* pSettings) {
    int nRecommendedHeight = pSettings->GetInt("setting.recommendedheight", -1);
    int nHeight = pSettings->GetInt("setting.defaultresheight", 800);
    if (pSettings->GetInt("setting.high_dpi", 0)) {
        float flContentsScale = Plat_GetMonitorContentsScale(Plat_GetDefaultMonitorIndex());
        if (flContentsScale > 1.0f)
            nHeight = static_cast<int>(nHeight * flContentsScale);
    }
    float flScale = 1.0f;
    if (nRecommendedHeight > 0 && nRecommendedHeight < nHeight) {
        flScale = static_cast<float>(Max<int>(nRecommendedHeight, MIN_RENDER_HEIGHT)) / nHeight;
        flScale = Min(Max(flScale, 0.4f), 1.0f);
    }
    mat_viewportscale.SetValue(flScale);
    pSettings->SetFloat("setting.mat_viewportscale", flScale);
}
