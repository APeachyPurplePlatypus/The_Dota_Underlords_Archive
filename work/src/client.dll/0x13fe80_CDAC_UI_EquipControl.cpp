// src: RTTI (.?AVCDAC_UI_EquipControl@@ in client.dll:0x13fe80)
// Reconstructed CDAC_UI_EquipControl::BSetProperty.

#include "../../include/source2/client_dac_ui_equip_control.h"

bool CDAC_UI_EquipControl::BSetProperty(panorama::CPanoramaSymbol symName, const char* pszValue) {
    static panorama::CPanoramaSymbol s_symGlobalLoadoutSlot("global_loadout_slot");

    if (symName.m_nId == s_symGlobalLoadoutSlot.m_nId) {
        m_nLoadoutSlot = EquipControl_ParseLoadoutSlot(pszValue);
        if (m_nLoadoutSlot != 0) {
            SetEquippedItem(g_nEquipControlDefaultItem);
        }
    }
    return BSetPropertyBase(symName, pszValue);
}
