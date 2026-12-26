// src: str "WorldText: %s %f" (client.dll:0xe8cf58); caller C_PointWorldText client.dll:0x87b8e0, 0x87b9c0
#include "../../include/source2/interfaces/ifontmanager.h"
#include "../../include/source2/tier0/basetypes.h"
#include "../../include/source2/tier1/utlstring.h"

// guess: name. The font of a world text: one alias per face name and size. client.dll:0x87b130 (205 B)
uint32_t GetWorldTextFont(const char* pszFontName, float flFontSize) {
    float flTall = Min(Max(flFontSize, 1.0f), 255.0f);
    CUtlString strAlias;
    strAlias.Format("WorldText: %s %f", pszFontName, flTall);
    return g_pFontManager->CreateFontWithWeight(strAlias.Get(), pszFontName, static_cast<int>(flTall), 0, false, 400, 0, 0, 0);
}
