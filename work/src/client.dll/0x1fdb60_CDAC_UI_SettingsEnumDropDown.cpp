// src: RTTI CDAC_UI_SettingsEnumDropDown, client.dll:0x1fdb60
#include "source2/client_settings_enum_dropdown.h"
#include <string.h>

// src: guess - select the menu option matching the bound setting or convar.
void CDAC_UI_SettingsEnumDropDown::RefreshFromConVar()
{
    char buffer[512];
    const char* value;
    if (m_nSetting != UINT64_MAX) {
        if (!g_pClientSettings->GetString(m_nSetting, buffer, sizeof(buffer), m_Slot))
            return;
        value = buffer;
    } else {
        if (!m_ConVar.IsValid())
            return;
        value = m_ConVar.GetString();
    }
    if (!value)
        return;

    auto menu = m_pDropDownMenu;
    int count = ResolveMenu(menu)->GetChildCount();
    for (int i = 0; i < count; ++i) {
        auto currentMenu = m_pDropDownMenu;
        panorama::CPanel2D* option = ResolveMenu(currentMenu)->GetChild(i);
        if (!strcmp(value, option->m_pPanel->GetAttribute("value", ""))) {
            SetSelected(option->m_pPanel->GetID(), true);
            UpdateSelection(true);
            break;
        }
    }
}
