// A click on one of the radio buttons of a setting stores the value of that button.
#include "../../include/source2/client_ui_settings_enum.h"
#include "include/p5_panorama_buttons.h"

// client.dll:0x1fd540 (439 B)
bool CDAC_UI_SettingsEnum::OnOptionActivated(const panorama::CPanelPtr<panorama::IUIPanel>& pPanel) {
    if (pPanel.GetUIPanel()->GetPanelType() != panorama::CRadioButton::GetStaticPanelType())
        return false;

    if (m_nSetting != UINT64_MAX) {
        char szDefault[512];
        if (g_pClientSettings->GetDefaultString(m_nSetting, szDefault, sizeof(szDefault))) {
            const char* pszValue = pPanel.GetUIPanel()->GetAttribute("value", szDefault);
            g_pClientSettings->SetString(m_nSetting, pszValue, m_nSlot);
        }
    } else if (m_ConVar.IsValid()) {
        const char* pszValue = pPanel.GetUIPanel()->GetAttribute("value", m_ConVar.GetDefault());
        m_ConVar.SetValue(pszValue);
    }
    return false;
}
