// src: RTTI CDAC_UI_SettingsCheckbox, client.dll:0x1fc9f0
#include "source2/client_ui_settings_checkbox.h"
#include "source2/panorama/parsed_panel_property.h" // read at client.dll:0x1fcb89, 0x1fcb99

namespace panorama {
bool BParseStyleFloat(float* out, const char* text, const char** end); // src: client.dll:0xb3a290
bool BParseStyleBool(const char* text, bool* out); // src: client.dll:0xb3bdc0
}

extern bool g_bRegisterStringTokens; // src: client.dll:0x112d9a8
extern uint32_t MurmurHash2(const char* text, uint32_t seed); // src: client.dll:0xbf8b40
extern "C" __declspec(dllimport) void RegisterStringToken(uint32_t hash, const char* text, bool caseSensitive, bool store);

// src: str "convar", "text", "invert", "checkedvalue", "uncheckedvalue"
bool CDAC_UI_SettingsCheckbox::BSetProperties(const CUtlVector<panorama::ParsedPanelProperty_t>& properties) {
    static panorama::CPanoramaSymbol s_convar("convar");
    static panorama::CPanoramaSymbol s_text("text");
    static panorama::CPanoramaSymbol s_invert("invert");
    static panorama::CPanoramaSymbol s_checked("checkedvalue");
    static panorama::CPanoramaSymbol s_unchecked("uncheckedvalue");

    bool bound = false;
    bool valid = true;
    for (int i = 0; i < properties.Count(); ++i) {
        const auto& property = properties[i];
        if (property.m_Name == s_convar) {
            const char* value = property.m_pchValue;
            CUtlStringToken token{};
            if (value && *value) {
                token.m_nHashCode = MurmurHash2(value, 0x31415926u);
                if (g_bRegisterStringTokens)
                    RegisterStringToken(token.m_nHashCode, value, false, true);
            }
            m_nSetting = g_pClientSettings->FindSetting(token, -1);
            if (m_nSetting != UINT64_MAX) {
                m_Slot = g_pClientSettings->GetSettingScope(m_nSetting) == 3 ? 0 : -1;
                bound = true;
            } else {
                m_ConVar.Init(property.m_pchValue, false);
                if (m_ConVar.IsValid()) {
                    m_ConVar.m_pConVar->AddFlags(0x200000000LL);
                    bound = true;
                } else {
                    valid = false;
                }
            }
        } else if (property.m_Name == s_text) {
            SetText(property.m_pchValue, 0);
        } else if (property.m_Name == s_invert) {
            if (!panorama::BParseStyleBool(property.m_pchValue, &m_bInvert))
                valid = false;
        } else if (property.m_Name == s_checked) {
            if (panorama::BParseStyleFloat(&m_flChecked, property.m_pchValue, nullptr))
                m_bUseFloat = true;
            else {
                valid = false;
                continue;
            }
        } else if (property.m_Name == s_unchecked) {
            if (panorama::BParseStyleFloat(&m_flUnchecked, property.m_pchValue, nullptr))
                m_bUseFloat = true;
            else
                valid = false;
        } else if (!BSetProperty(property.m_Name, property.m_pchValue)) {
            valid = false;
        }
    }

    if (m_nSetting != UINT64_MAX) {
        const int type = m_bUseFloat ? 5 : 0;
        if (g_pClientSettings->GetSettingType(m_nSetting) != type)
            return false;
    }
    if (bound && valid)
        RefreshFromConVar();
    return valid;
}
