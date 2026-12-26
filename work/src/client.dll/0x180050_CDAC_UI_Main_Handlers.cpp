// src: RTTI .?AVCDAC_UI_Main@@ (handlers registered by the constructor client.dll:0x178ed0); str "saves/autosave.kv3",
//      "AutoSaveExists", "Page_%s", "dashboard_page_class"
#include "source2/client_ui_main.h"
#include "source2/filesystem.h"
#include "source2/tier1/fmtstr.h"

// client.dll:0x17e980
bool CDAC_UI_Main::OnDropDownSelectionChanged(const panorama::CPanelPtr<panorama::IUIPanel>& hDropDown) {
    if (m_Refresh.m_pHudModeDropdown && hDropDown.Get() == m_Refresh.m_pHudModeDropdown->UIPanel())
        ApplyHudModeSelection(m_Refresh.m_pHudModeDropdown);
    return true;
}

// client.dll:0x180050
bool CDAC_UI_Main::OnUpdateAutoSave() {
    if (filesystem->FileExists("saves/autosave.kv3", "DEFAULT_WRITE_PATH"))
        filesystem->RemoveFile("saves/autosave.kv3", "DEFAULT_WRITE_PATH");
    m_Refresh.m_bState6c = filesystem->FileExists("saves/autosave.kv3", "DEFAULT_WRITE_PATH");
    m_pPanel->SetHasClass("AutoSaveExists", m_Refresh.m_bState6c);
    return true;
}

// client.dll:0x182560
bool CDAC_UI_Main::OnPageManagerActivatedPage(const panorama::CPanelPtr<panorama::IUIPanel>& hManager,
                                              panorama::CPanel2D* pOldPage, panorama::CPanel2D* pPage) {
    SwitchClass("dashboard_page_class", pPage ? CFmtStr("Page_%s", pPage->m_pPanel->GetID()).Access() : "");
    return false;
}
