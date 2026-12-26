// src: RTTI CDAC_UI_SettingsEnum, secondary CDAC_iConvarPanoramaSetter interface.
#include "source2/client_settings.h"
#include "source2/client_ui_settings_convar.h"
#include "source2/panorama/panel2d.h"

extern "C" __declspec(dllimport) int V_stricmp_fast(const char*, const char*); // src: imp:tier0.dll!V_stricmp_fast

class CDAC_UI_SettingsEnum : public panorama::CPanel2D, public CDAC_iConvarPanoramaSetter {
public:
    void RefreshFromConVar() override;
    ConVarRef* GetConVarRef() override;
    uint64_t GetSettingHandle() const override;
    CSplitScreenSlot GetSettingSlot() const override;

    ConVarRef m_ConVar;
    uint64_t m_nSetting;
    CSplitScreenSlot m_nSlot;
    panorama::CPanel2D* m_pLabel;
    panorama::CPanel2D* m_pOptions;
};

// src: guess - select the options whose value matches the bound setting.
void CDAC_UI_SettingsEnum::RefreshFromConVar()
{
    if (!m_pOptions)
        return;

    char buffer[512];
    const char* value;
    if (m_nSetting != UINT64_MAX) {
        if (!g_pClientSettings->GetString(m_nSetting, buffer, sizeof(buffer), m_nSlot))
            return;
        value = buffer;
    } else {
        if (!m_ConVar.IsValid())
            return;
        value = m_ConVar.GetString();
    }
    if (!value)
        return;

    int count = m_pOptions->GetChildCount();
    for (int i = 0; i < count; ++i) {
        panorama::CPanel2D* option = m_pOptions->GetChild(i);
        const char* optionValue = option->m_pPanel->GetAttribute("value", static_cast<const char*>(nullptr));
        if (optionValue && !V_stricmp_fast(optionValue, value))
            option->SetSelected(true);
    }
}
