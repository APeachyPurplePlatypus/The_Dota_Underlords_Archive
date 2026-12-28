// The chosen option of a settings drop-down stores its value in the setting or console variable.
#include "../../include/source2/client_settings_enum_dropdown.h"

// client.dll:0x1fdd80 (297 B)
bool CDAC_UI_SettingsEnumDropDown::OnSelectionChanged(const panorama::CPanelPtr<panorama::IUIPanel>& pPanel) {
    panorama::CPanel2D* pOption = m_pOption.Get();
    if (!pOption)
        return false;

    if (m_nSetting != UINT64_MAX) {
        char szDefault[512];
        if (g_pClientSettings->GetDefaultString(m_nSetting, szDefault, sizeof(szDefault))) {
            const char* pszValue = pOption->m_pPanel->GetAttribute("value", szDefault);
            g_pClientSettings->SetString(m_nSetting, pszValue, m_Slot);
        }
    } else if (m_ConVar.IsValid()) {
        m_ConVar.SetValue(pOption->m_pPanel->GetAttribute("value", m_ConVar.GetDefault()));
        return true;
    }
    return false;
}
