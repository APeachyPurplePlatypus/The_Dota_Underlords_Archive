#include "source2/client_ui_settings_checkbox.h"

// src: guess - client.dll:0x1fced0, refresh the toggle from its bound value.
void CDAC_UI_SettingsCheckbox::RefreshFromConVar() {
    bool checked;
    if (m_nSetting != UINT64_MAX) {
        if (m_bUseFloat) {
            const float* value = static_cast<const float*>(g_pClientSettings->GetValue(m_nSetting, 5, m_Slot));
            if (!value)
                return;
            checked = IsCheckedValue(*value);
        } else {
            const bool* value = static_cast<const bool*>(g_pClientSettings->GetValue(m_nSetting, 0, m_Slot));
            if (!value)
                return;
            checked = *value;
        }
    } else {
        if (!m_ConVar.IsValid())
            return;
        checked = m_bUseFloat ? IsCheckedValue(m_ConVar.GetFloat()) : m_ConVar.GetBool();
    }
    if (m_bInvert)
        checked = !checked;
    SetSelected(checked);
}
