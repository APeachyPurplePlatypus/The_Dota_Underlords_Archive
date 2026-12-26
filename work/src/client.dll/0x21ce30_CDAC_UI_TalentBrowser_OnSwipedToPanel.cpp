// src: RTTI .?AVCDAC_UI_TalentBrowser@@ (event "SwipedToPanel", registered in the panel factory client.dll:0x21c240);
//      str "talent_header", "NoLeft", "NoRight"
#include "include/p3_dac_ui_factory_panels.h"

using namespace panorama;

// client.dll:0x21ce30
bool CDAC_UI_TalentBrowser::OnSwipedToPanel(const CPanelPtr<IUIPanel>& pPanel) {
    for (int i = 0; i < m_pTalentOptions->m_pPanel->GetChildCount(); ++i) {
        IUIPanel* pChildUI = m_pTalentOptions->m_pPanel->GetChild(i);
        CPanel2D* pChild = pChildUI ? static_cast<CPanel2D*>(pChildUI->ClientPtr()) : nullptr;
        if (pPanel.Get() == pChild->UIPanel()) {
            // The first option is for level 15, the following ones for five levels more each.
            SetDialogVariable("level", 5 * (i + 3));
            SetDialogVariableLocString("talent_header", "#DAC_Underlord_TalentsSelectHeader_Future");
            m_pPanel->SetHasClass("NoLeft", i == 0);
            const bool bLast = i == m_pTalentOptions->m_pPanel->GetChildCount() - 2;
            m_pPanel->SetHasClass("NoRight", bLast);
            break;
        }
    }
    return true;
}
