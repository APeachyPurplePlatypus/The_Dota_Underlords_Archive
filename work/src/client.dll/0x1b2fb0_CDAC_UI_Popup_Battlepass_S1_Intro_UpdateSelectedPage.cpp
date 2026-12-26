// src: RTTI (.?AVCDAC_UI_Popup_Battlepass_S1_Intro@@), str "SelectedPage%d" @ 0xd39738,
//      "SelectedPage" @ 0xd34088, "Selected" @ 0xd23cb0; client.dll:0x1b2fb0 (308 B).

#include "source2/client_ui_popup_battlepass_s1_intro.h"
#include "source2/tier1/fmtstr.h"

void CDAC_UI_Popup_Battlepass_S1_Intro::UpdateSelectedPage() {
    SwitchClass("SelectedPage", CFmtStr("SelectedPage%d", m_nSelectedPage + 1));

    for (int i = 0; i < m_pCarouselContent->GetChildCount(); ++i) {
        m_pCarouselContent->GetChild(i)->m_pPanel->SetHasClass("Selected", i == m_nSelectedPage);
    }

    for (int i = 0; i < m_pItemPips->GetChildCount(); ++i) {
        m_pItemPips->GetChild(i)->m_pPanel->SetHasClass("Selected", i == m_nSelectedPage);
    }
}
