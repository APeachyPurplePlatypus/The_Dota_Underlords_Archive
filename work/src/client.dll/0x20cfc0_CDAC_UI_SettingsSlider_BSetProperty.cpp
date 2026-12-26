// src: RTTI CDAC_UI_SettingsSlider, CDAC_iConvarPanoramaSetter at +0x20.
#include "source2/client_ui_settings_convar.h"
#include "source2/panorama_panel2d.h"

#include "source2/client_settings.h"

#include <stdlib.h>

namespace panorama { class CSlider; }

class CDAC_UI_SettingsSlider : public panorama::CPanel2D, public CDAC_iConvarPanoramaSetter {
public:
    bool BSetProperty(panorama::CPanoramaSymbol name, const char* value) override;
    void RefreshFromConVar() override;
    ConVarRef* GetConVarRef() override;
    uint64_t GetSettingHandle() const override;
    CSplitScreenSlot GetSettingSlot() const override;

    // src: guess - text and display properties in 0x20cfc0 and formatting in 0x20d4b0.
    panorama::CLabel* m_pTitle;
    panorama::CLabel* m_pValueLabel;
    panorama::CSlider* m_pSlider;
    ConVarRef m_ConVar;
    uint64_t m_nSetting;
    int m_nSettingType;
    CSplitScreenSlot m_Slot;
    float m_flMin;
    float m_flMax;
    float m_flMinDisplayPercentage;
    float m_flValue100Percent;
    bool m_bPercentage;
    bool m_bInvert;
    bool m_bDisableIfOutOfRange;
    bool m_bOutOfRange;
    int m_nDisplayPrecision;
};

namespace panorama {
bool BParseStyleBool(const char* text, bool* out); // src: client.dll:0xb3bdc0
}

extern bool g_bRegisterStringTokens; // src: client.dll:0x112d9a8
extern uint32_t MurmurHash2(const char* text, uint32_t seed); // src: client.dll:0xbf8b40
extern "C" __declspec(dllimport) void RegisterStringToken(uint32_t hash, const char* text, bool caseSensitive, bool store);
extern "C" __declspec(dllimport) void Warning(const char* format, ...);

// src: str "convar", "displayprecision", "disableifoutofrange"
bool CDAC_UI_SettingsSlider::BSetProperty(panorama::CPanoramaSymbol name, const char* value) {
    static panorama::CPanoramaSymbol s_convar("convar");
    static panorama::CPanoramaSymbol s_min("min");
    static panorama::CPanoramaSymbol s_max("max");
    static panorama::CPanoramaSymbol s_text("text");
    static panorama::CPanoramaSymbol s_percentage("percentage");
    static panorama::CPanoramaSymbol s_mindisplaypercentage("mindisplaypercentage");
    static panorama::CPanoramaSymbol s_invert("invert");
    static panorama::CPanoramaSymbol s_displayprecision("displayprecision");
    static panorama::CPanoramaSymbol s_value100percent("value100percent");
    static panorama::CPanoramaSymbol s_disableifoutofrange("disableifoutofrange");

    if (name == s_convar) {
        CUtlStringToken token{};
        if (value && *value) {
            token.m_nHashCode = MurmurHash2(value, 0x31415926u);
            if (g_bRegisterStringTokens)
                RegisterStringToken(token.m_nHashCode, value, false, true);
        }
        m_nSetting = g_pClientSettings->FindSetting(token, -1);
        if (m_nSetting != UINT64_MAX) {
            m_nSettingType = g_pClientSettings->GetSettingType(m_nSetting);
            if (m_nSettingType != 1 && m_nSettingType != 5) {
                Warning("Configuration value %s's value type is not supported by settings sliders\n", value);
                m_nSetting = UINT64_MAX;
                m_nSettingType = -1;
                return false;
            }
            m_Slot = g_pClientSettings->GetSettingScope(m_nSetting) == 3 ? 0 : -1;
        } else {
            m_ConVar.Init(value, false);
            if (!m_ConVar.IsValid())
                return false;
        }
        return true;
    }
    if (name == s_min) {
        m_flMin = static_cast<float>(atof(value));
        return true;
    }
    if (name == s_max) {
        m_flMax = static_cast<float>(atof(value));
        return true;
    }
    if (name == s_text) {
        m_pTitle->SetText(value, 0);
        return true;
    }
    if (name == s_percentage)
        return panorama::BParseStyleBool(value, &m_bPercentage);
    if (name == s_value100percent) {
        m_flValue100Percent = static_cast<float>(atof(value));
        return true;
    }
    if (name == s_mindisplaypercentage) {
        m_flMinDisplayPercentage = static_cast<float>(atof(value));
        return true;
    }
    if (name == s_invert)
        return panorama::BParseStyleBool(value, &m_bInvert);
    if (name == s_displayprecision) {
        const int precision = atoi(value);
        const int capped = __min(16, precision);
        m_nDisplayPrecision = capped >= 0 ? capped : 0;
        return true;
    }
    if (name == s_disableifoutofrange)
        return panorama::BParseStyleBool(value, &m_bDisableIfOutOfRange);
    return CPanel2D::BSetProperty(name, value);
}
