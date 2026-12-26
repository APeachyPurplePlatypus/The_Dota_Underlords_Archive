// src: RTTI (.?AVCDAC_DB_Control_Rank@@ in client.dll:0x09e5c0)
// Reconstructed CDAC_DB_Control_Rank::BSetProperty.

#include "../../include/source2/client_dac_db_control_rank.h"

bool CDAC_DB_Control_Rank::BSetProperty(panorama::CPanoramaSymbol symName, const char* pszValue) {
    static panorama::CPanoramaSymbol s_symNoHeader("noheader");

    if (symName.m_nId == s_symNoHeader.m_nId) {
        m_bNoHeader = true;
        return true;
    }
    return BSetPropertyBase(symName, pszValue);
}
