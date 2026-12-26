// src: RTTI CDAC_UI_Banner_Paintin; handler registered by the constructor 0x114be0 for DACRemoveBannerPaintin
// Own TU: next to RemovePaintin (0x1155d0_... source) the compiler inlines it here; the shipped handler calls it.
#include <string.h>
#include "../../include/source2/client_ui_banner_paintin.h"

// client.dll:0x115750
bool CDAC_UI_Banner_Paintin::OnRemoveBannerPaintin(const char* pchBannerID)
{
    const char* pchID = m_pPanel->GetID();
    if (strcmp(pchBannerID, pchID) == 0) {
        RemovePaintin();
        return true;
    }
    return false;
}
