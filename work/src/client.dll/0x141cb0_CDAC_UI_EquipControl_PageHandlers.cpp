// src: events "DACEquipControlPageLeft" (0x10a8b54) and "DACEquipControlPageRight" (0x10a8b58), registered by the
//      CDAC_UI_EquipControl constructor client.dll:0x13fb90
#include "source2/client_dac_ui_equip_control.h"

// client.dll:0x141cb0
bool CDAC_UI_EquipControl::OnPageLeft() {
    if (--m_nCurrentPage < 0)
        m_nCurrentPage = 0;
    SetEquippedItem(g_nEquipControlDefaultItem);
    return true;
}

// client.dll:0x141cf0
bool CDAC_UI_EquipControl::OnPageRight() {
    if (++m_nCurrentPage > m_nLastPage)
        m_nCurrentPage = m_nLastPage;
    SetEquippedItem(g_nEquipControlDefaultItem);
    return true;
}
