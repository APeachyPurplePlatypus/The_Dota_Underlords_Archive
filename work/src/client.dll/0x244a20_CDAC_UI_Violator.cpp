// src: RTTI .?AVCDAC_UI_Violator@@ (client.dll): BSetProperty override (slot 26) and the two event handlers.
// Area game. BSetProperty row recorded on 14.29.30037 with /d2OptimizeMagicStatics-; the new rows on 14.29.30148
// with /Ob3 /d2OptimizeMagicStatics- /fp:fast (BSetProperty is identical on both).
#define PANORAMA_GAME_INLINE_NEW
#include "../../include/source2/client_dac_ui_violator.h"

using namespace panorama;

// client.dll:0x244a20
bool CDAC_UI_Violator::BSetProperty(CPanoramaSymbol symName, const char* pchValue) {
    static CPanoramaSymbol s_symName("name");

    if (symName.m_nId == s_symName.m_nId) {
        m_sName = pchValue;
        bool bAcknowledged = true;
        if (GetDACViolatorManager()->m_bLoaded)
            bAcknowledged = IsAcknowledged(m_sName.Get());
        m_pPanel->SetHasClass("Acknowledged", bAcknowledged);
        return true;
    }
    return CPanel2D::BSetProperty(symName, pchValue);
}

// client.dll:0x244b70
bool CDAC_UI_Violator::OnAcknowledgeViolator(const char* pchName) {
    if (strcmp(pchName, m_sName.Get()) != 0)
        return false;
    m_pPanel->SetHasClass("Acknowledged", true);
    return true;
}

// client.dll:0x244bd0
bool CDAC_UI_Violator::OnViolatorManagerInitialized() {
    bool bAcknowledged = true;
    if (GetDACViolatorManager()->m_bLoaded)
        bAcknowledged = IsAcknowledged(m_sName.Get());
    m_pPanel->SetHasClass("Acknowledged", bAcknowledged);
    return true;
}
