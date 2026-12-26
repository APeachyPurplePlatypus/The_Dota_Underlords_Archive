#include "source2/client_ui_settings_checkbox.h"

// src: guess - slot 79 toggles the panel and writes the new value to its binding.
bool CDAC_UI_SettingsCheckbox::OnToggleActivated() {
    bool handled = CToggleButton::OnToggleActivated();
    bool checked = m_pPanel->IsSelected();
    if (m_bInvert)
        checked = !checked;

    if (m_nSetting != UINT64_MAX) {
        if (m_bUseFloat)
            g_pClientSettings->Set(m_nSetting, checked ? m_flChecked : m_flUnchecked, m_Slot);
        else
            g_pClientSettings->Set(m_nSetting, checked, m_Slot);
    } else if (m_ConVar.IsValid()) {
        if (m_bUseFloat) {
            m_ConVar.SetValue(checked ? m_flChecked : m_flUnchecked);
        } else {
            m_ConVar.SetValue(checked);
        }
    }
    return handled;
}
