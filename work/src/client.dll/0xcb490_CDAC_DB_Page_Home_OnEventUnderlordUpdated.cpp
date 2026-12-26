// src: RTTI .?AVCDAC_DB_Page_Home@@ (handler registered by the constructor client.dll:0xc9610)
#include "include/w193_entity_lookup.h"
#include "source2/client_dac_ui_underlord_scene_panel.h"
#include "source2/client_dac_underlord.h"
#include "source2/client_ui_main.h"
#include "source2/client_ui_panel_layouts.h"

// client.dll:0xcb490
bool CDAC_DB_Page_Home::OnEventUnderlordUpdated(uint32_t nEventID, UnderlordID_t nUnderlordID) {
    SetUnderlord(nUnderlordID);
    CBaseHandle hUnderlord = g_pDACUIMain->m_pUnderlordPortrait->m_hUnderlord;
    C_DAC_Underlord* pUnderlord = static_cast<C_DAC_Underlord*>(EntityFromHandle(hUnderlord));
    if (pUnderlord)
        pUnderlord->m_bOutfitUpdateQueued = true;
    return true;
}
