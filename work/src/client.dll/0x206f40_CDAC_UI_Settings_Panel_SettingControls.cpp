// Refreshes, or resets to the default, every setting control below a panel of the settings dialog.
#include "../../include/source2/client_ui_settings_panel.h"
#include "../../include/source2/client_ui_settings_checkbox.h"
#include "../../include/source2/client_ui_settings_enum.h"
#include "../../include/source2/client_settings_enum_dropdown.h"
#include "../../include/source2/client_ui_settings_slider.h"

// The settings interface of a panel, or null when the panel is none of the four setting controls. guess: name
// src: expanded in client.dll:0x206f40 and 0x20a5e0
static inline CDAC_iConvarPanoramaSetter* SettingControlOfPanel(panorama::CPanel2D* pPanel) {
    if (pPanel->GetPanelType() == CDAC_UI_SettingsSlider::GetStaticPanelType())
        return static_cast<CDAC_UI_SettingsSlider*>(pPanel);
    if (pPanel->GetPanelType() == CDAC_UI_SettingsCheckbox::GetStaticPanelType())
        return static_cast<CDAC_UI_SettingsCheckbox*>(pPanel);
    if (pPanel->GetPanelType() == CDAC_UI_SettingsEnum::GetStaticPanelType())
        return static_cast<CDAC_UI_SettingsEnum*>(pPanel);
    if (pPanel->GetPanelType() == CDAC_UI_SettingsEnumDropDown::GetStaticPanelType())
        return static_cast<CDAC_UI_SettingsEnumDropDown*>(pPanel);
    return nullptr;
}

// client.dll:0x206f40 (294 B)
void CDAC_UI_Settings_Panel::UpdateVideoControls(panorama::CPanel2D* pContainer) {
    for (int i = 0; i < pContainer->GetChildCount(); ++i) {
        panorama::CPanel2D* pChild = pContainer->GetChild(i);
        if (pChild) {
            if (CDAC_iConvarPanoramaSetter* pControl = SettingControlOfPanel(pChild)) {
                pControl->RefreshFromConVar();
                continue;
            }
        }
        UpdateVideoControls(pChild);
    }
}

// client.dll:0x20a5e0 (461 B)
void CDAC_UI_Settings_Panel::ResetSettingsIn(panorama::CPanel2D* pContainer) {
    if (!pContainer)
        return;
    const int nChildren = pContainer->GetChildCount();
    for (int i = 0; i < nChildren; ++i) {
        panorama::CPanel2D* pChild = pContainer->GetChild(i);
        ResetSettingsIn(pChild);
        if (!pChild)
            continue;
        CDAC_iConvarPanoramaSetter* pControl = SettingControlOfPanel(pChild);
        if (!pControl)
            continue;
        const uint64_t hSetting = pControl->GetSettingHandle();
        if (hSetting != ~0ull) {
            g_pClientSettings->ResetToDefault(hSetting, pControl->GetSettingSlot());
        } else {
            ConVarRef* pConVar = pControl->GetConVarRef();
            if (pConVar->IsValid())
                pConVar->SetValue(pConVar->GetDefault());
        }
        pControl->RefreshFromConVar();
    }
}
