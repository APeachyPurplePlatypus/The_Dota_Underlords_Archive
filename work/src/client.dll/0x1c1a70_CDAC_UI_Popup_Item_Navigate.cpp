// src: RTTI (.?AVCDAC_UI_Popup_Item@@, vtable client.dll:0xd3bda8 slot 8 -> 0x1c1b90);
//      str "ItemPopupSetNext" (event client.dll:0x10a9148 -> handler 0x1c1a70),
//          "ItemPopupSetPrevious" (event client.dll:0x10a9144 -> handler 0x1c1b10).
// Canonical recipe: game (14.29.30148, --profile valve, /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include).

#include "source2/client_ui_popup_item.h"
#include "source2/dac_definitions.h"
#include "source2/panorama_panel2d.h"

// src: public Source SDK inputsystem/ButtonCode.h
enum ButtonCode_t {
    KEY_ESCAPE = 70,
    KEY_LEFT = 89,
    KEY_RIGHT = 91,
};

// client.dll:0x1c1a70 (146 B, 3 CHAININFO chunks)
// src: event "ItemPopupSetNext" registered in CDAC_UI_Popup_Item constructor (0x1c3c2d)
bool CDAC_UI_Popup_Item::OnItemPopupSetNext() {
    int32_t nItemID = m_pSelectedItem->m_nID;
    for (int i = 0; i < m_vecEntries.Count(); ++i) {
        if (m_pSelectedItem == m_vecEntries[i]) {
            int nNext = (i + 1 == m_vecEntries.Count()) ? 0 : (i + 1);
            nItemID = m_vecEntries[nNext]->m_nID;
            break;
        }
    }
    SelectItem(nItemID, -1);
    return true;
}

// client.dll:0x1c1b10 (120 B, 3 CHAININFO chunks)
// src: event "ItemPopupSetPrevious" registered in CDAC_UI_Popup_Item constructor (0x1c3be8)
bool CDAC_UI_Popup_Item::OnItemPopupSetPrevious() {
    int32_t nItemID = m_pSelectedItem->m_nID;
    for (int i = 0; i < m_vecEntries.Count(); ++i) {
        if (m_pSelectedItem == m_vecEntries[i]) {
            int nPrev = (i - 1 < 0) ? (m_vecEntries.Count() - 1) : (i - 1);
            nItemID = m_vecEntries[nPrev]->m_nID;
            break;
        }
    }
    SelectItem(nItemID, -1);
    return true;
}

// client.dll:0x1c1b90 (315 B, 6 CHAININFO chunks)
// src: CDAC_UI_Popup_Item vtable slot 8 (0xd3bda8 + 0x40)
bool CDAC_UI_Popup_Item::OnKeyDown(const panorama::KeyData_t& code) {
    if (code.m_nKeyCode == KEY_ESCAPE) {
        ClosePopup(nullptr);
        return true;
    }
    if (code.m_nKeyCode == KEY_RIGHT) {
        return OnItemPopupSetNext();
    }
    if (code.m_nKeyCode == KEY_LEFT) {
        return OnItemPopupSetPrevious();
    }
    return false;
}
