// src: RTTI (.?AVCDAC_Wanted_Poster_Title@@ in client.dll:0x244d10)
// Reconstructed CDAC_Wanted_Poster_Title::BSetProperty.

#include "../../include/source2/client_dac_wanted_poster_title.h"

bool CDAC_Wanted_Poster_Title::BSetProperty(panorama::CPanoramaSymbol sym, void* pVal) {
    panorama::CPanoramaSymbol symCustomBG("customBGStyle");
    if (sym.m_nId == symCustomBG.m_nId) {
        return WantedPoster_ParseInt(pVal, &m_nCustomBGStyle) != false;
    }
    return WantedPoster_BaseSetProperty(this, sym, pVal);
}
