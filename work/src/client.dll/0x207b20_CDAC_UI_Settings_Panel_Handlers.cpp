// src: RTTI .?AVCDAC_UI_Settings_Panel@@ (client.dll). Handlers registered by the constructor client.dll:0x2059b0
// (event names from the symbol initialisers). Area game.
#include "../../include/source2/client_ui_settings_panel.h"

using namespace panorama;

// client.dll:0x207b20; event "DACSetVideoDefaults"
bool CDAC_UI_Settings_Panel::OnSetVideoDefaults() {
    ResetSettingsIn(m_pVideoTabContent);
    m_pUseNativeResolution->SetSelected(true);
    CPanel2D* pCustom = m_pCustomVideoResolution;
    pCustom->m_pPanel->SetEnabled(false);
    for (int i = 0; i < pCustom->m_pPanel->GetChildCount(); i++) {
        IUIPanel* pChild = pCustom->m_pPanel->GetChild(i);
        SetChildEnabled(pChild ? static_cast<CPanel2D*>(pChild->ClientPtr()) : nullptr, false);
    }
    UpdateVideoPresetControls();
    UpdateAdvancedVideoControls();
    OnApplyResolutionChoice();
    return true;
}

// client.dll:0x207bf0; event "DACSetAudioDefaults"
bool CDAC_UI_Settings_Panel::OnSetAudioDefaults() {
    ResetSettingsIn(m_pAudioSettings);
    return true;
}

// client.dll:0x207f20; event "DACEnableCustomResolution"
bool CDAC_UI_Settings_Panel::OnEnableCustomResolution(int nEnable) {
    CPanel2D* pCustom = m_pCustomVideoResolution;
    bool bEnable = nEnable == 1;
    pCustom->m_pPanel->SetEnabled(bEnable);
    for (int i = 0; i < pCustom->m_pPanel->GetChildCount(); i++) {
        IUIPanel* pChild = pCustom->m_pPanel->GetChild(i);
        SetChildEnabled(pChild ? static_cast<CPanel2D*>(pChild->ClientPtr()) : nullptr, bEnable);
    }
    if (nEnable != 1)
        UpdateAdvancedVideoControls();
    return true;
}

// client.dll:0x20b220; event "DACOpenMicSettingChanged": the two voice-mode panels are exclusive.
bool CDAC_UI_Settings_Panel::OnOpenMicSettingChanged(const CPanelPtr<IUIPanel>& hPanel) {
    CPanel2D* pPanel = ToPanel2D(hPanel.Get());
    if (!pPanel)
        return false;
    if (pPanel->m_pPanel->IsSelected()) {
        CPanel2D* pOther = m_pOpenMicButton;
        if (pPanel == pOther)
            pOther = m_pPushToTalkButton;
        pOther->SetSelected(false);
    }
    return true;
}
