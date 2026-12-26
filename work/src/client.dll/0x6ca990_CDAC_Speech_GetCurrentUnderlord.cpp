// src: RTTI .?AVCDAC_Speech@@, .?AVC_DAC_Underlord@@ (dynamic_cast from .?AVC_BaseEntity@@); str "Underlord"
#include "include/w193_entity_lookup.h"
#include "source2/client_dac_ui_underlord_scene_panel.h"
#include "source2/client_dac_underlord.h"
#include "source2/client_ui_main.h"
#include "source2/dac_speech.h"

// client.dll:0x6ca990
C_DAC_Underlord* CDAC_Speech::GetCurrentUnderlord() {
    C_BaseEntity* pEntity = nullptr;
    if (m_vecPanels.Count() == 0) {
        if (g_pDACUIMain && g_pDACUIMain->m_pUnderlordPortrait)
            pEntity = g_pDACUIMain->m_pUnderlordPortrait->FindSceneEntity("Underlord");
        if (pEntity)
            return dynamic_cast<C_DAC_Underlord*>(pEntity);
        return nullptr;
    }

    CDAC_UI_UnderlordScenePanel* pPanel = m_vecPanels.Tail();
    if (!pPanel)
        return nullptr;
    CBaseHandle hUnderlord = pPanel->m_hUnderlord;
    return static_cast<C_DAC_Underlord*>(EntityFromHandle(hUnderlord));
}
