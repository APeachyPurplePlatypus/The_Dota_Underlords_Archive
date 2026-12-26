// src: RTTI (.?AVCDAC_UI_SettingsEnum@@, secondary .?AVCDAC_iConvarPanoramaSetter@@);
//      str ("convar" @ client.dll:0xd48a94, "text" @ 0xd1d6a0);
//      vtable slot BSetProperty (client.dll:0x1fd240, 424 B).

#include "source2/client_settings.h"
#include "source2/client_ui_settings_convar.h"
#include "source2/panorama_panel2d.h"

extern bool g_bRegisterStringTokens;                                                   // src: client.dll:0x112d9a8
extern uint32_t MurmurHash2(const char* text, uint32_t seed);                          // src: client.dll:0xbf8b40
extern "C" __declspec(dllimport) void RegisterStringToken(uint32_t hash, const char* text, bool caseSensitive, bool store);

// src: RTTI .?AVCDAC_UI_SettingsEnum@@ : panorama::CPanel2D, CDAC_iConvarPanoramaSetter
class CDAC_UI_SettingsEnum : public panorama::CPanel2D, public CDAC_iConvarPanoramaSetter {
public:
    bool BSetProperty(panorama::CPanoramaSymbol name, const char* value) override;
    void RefreshFromConVar() override;
    ConVarRef* GetConVarRef() override;
    uint64_t GetSettingHandle() const override;
    CSplitScreenSlot GetSettingSlot() const override;

    ConVarRef m_ConVar;              // +0x28
    uint64_t m_nSetting;             // +0x38
    CSplitScreenSlot m_nSlot;        // +0x40
    panorama::CLabel* m_pLabel;      // +0x48
    panorama::CPanel2D* m_pOptions;  // +0x50
};
static_assert(offsetof(CDAC_UI_SettingsEnum, m_ConVar) == 0x28, "m_ConVar");
static_assert(offsetof(CDAC_UI_SettingsEnum, m_nSetting) == 0x38, "m_nSetting");
static_assert(offsetof(CDAC_UI_SettingsEnum, m_nSlot) == 0x40, "m_nSlot");
static_assert(offsetof(CDAC_UI_SettingsEnum, m_pLabel) == 0x48, "m_pLabel");
static_assert(offsetof(CDAC_UI_SettingsEnum, m_pOptions) == 0x50, "m_pOptions");

// src: str "convar", "text" (client.dll:0x1fd240, 424 B)
bool CDAC_UI_SettingsEnum::BSetProperty(panorama::CPanoramaSymbol name, const char* value) {
    static panorama::CPanoramaSymbol s_convar("convar");
    static panorama::CPanoramaSymbol s_text("text");

    if (name == s_convar) {
        CUtlStringToken token{};
        if (value && *value) {
            token.m_nHashCode = MurmurHash2(value, 0x31415926u);
            if (g_bRegisterStringTokens)
                RegisterStringToken(token.m_nHashCode, value, false, true);
        }
        m_nSetting = g_pClientSettings->FindSetting(token, -1);
        if (m_nSetting != UINT64_MAX) {
            m_nSlot = g_pClientSettings->GetSettingScope(m_nSetting) == 3 ? 0 : -1;
        } else {
            m_ConVar.Init(value, false);
            if (!m_ConVar.IsValid())
                return false;
        }
    } else if (name == s_text) {
        m_pLabel->SetText(value, 0);
        return true;
    }

    return CPanel2D::BSetProperty(name, value);
}
