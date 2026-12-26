// src: RTTI CDAC_UI_SettingsEnumDropDown, client.dll:0x1fda10
#include "source2/client_settings_enum_dropdown.h"

extern bool g_bRegisterStringTokens; // src: client.dll:0x112d9a8
extern uint32_t MurmurHash2(const char* text, uint32_t seed); // src: client.dll:0xbf8b40
extern "C" __declspec(dllimport) void RegisterStringToken(uint32_t hash, const char* text, bool caseSensitive, bool store);

// src: str "convar" - bind a named setting, falling back to a console variable.
bool CDAC_UI_SettingsEnumDropDown::BSetProperty(panorama::CPanoramaSymbol symName, const char* value) {
    static panorama::CPanoramaSymbol s_convar("convar");
    if (symName == s_convar) {
        CUtlStringToken token{};
        if (value && *value) {
            token.m_nHashCode = MurmurHash2(value, 0x31415926u);
            if (g_bRegisterStringTokens)
                RegisterStringToken(token.m_nHashCode, value, false, true);
        }

        m_nSetting = g_pClientSettings->FindSetting(token, -1);
        if (m_nSetting != UINT64_MAX) {
            m_Slot = g_pClientSettings->GetSettingScope(m_nSetting) == 3 ? 0 : -1;
        } else {
            m_ConVar.Init(value, false);
            if (!m_ConVar.IsValid())
                return false;
        }
    }
    return CDropDown::BSetProperty(symName, value);
}
