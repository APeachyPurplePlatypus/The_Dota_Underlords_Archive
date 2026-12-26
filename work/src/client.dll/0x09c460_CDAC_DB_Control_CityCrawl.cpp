// src: RTTI (.?AVCDAC_DB_Control_CityCrawl@@ in client.dll:0x09c460)
// Reconstructed CDAC_DB_Control_CityCrawl::BSetProperty.

#include "../../include/source2/client_dac_db_control_citycrawl.h"

bool CDAC_DB_Control_CityCrawl::BSetProperty(panorama::CPanoramaSymbol symName, const char* pszValue) {
    static panorama::CPanoramaSymbol s_symLocalPlayer("localplayer");

    if (symName.m_nId == s_symLocalPlayer.m_nId) {
        SetLocalPlayer();
        return true;
    }
    return BSetPropertyBase(symName, pszValue);
}
