#pragma once
// src: expanded in client.dll:0x6caa60 (0x6caaa6) and 0x6cab80 (0x6cabe6, 0x6cac51): the C_DAC_Underlord a portrait panel shows,
//      null without a panel. guess: names
#include "w193_entity_lookup.h"
#include "source2/client_dac_ui_underlord_scene_panel.h"
#include "source2/client_dac_underlord.h"
#include "source2/client_ui_underlord_status.h"

inline C_DAC_Underlord* GetPortraitUnderlord(const CDAC_UI_UnderlordScenePanel* pPortrait) {
    if (pPortrait) {
        CBaseHandle hUnderlord = pPortrait->m_hUnderlord;
        return static_cast<C_DAC_Underlord*>(EntityFromHandle(hUnderlord));
    }
    return nullptr;
}

inline C_DAC_Underlord* CDAC_UI_UnderlordStatus::GetUnderlord() const {
    return GetPortraitUnderlord(m_pUnderlordPortrait);
}
