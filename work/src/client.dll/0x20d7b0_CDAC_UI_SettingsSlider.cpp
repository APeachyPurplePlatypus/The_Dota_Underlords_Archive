// src: RTTI CDAC_UI_SettingsSlider, CDAC_iConvarPanoramaSetter at +0x20.
#include "source2/client_ui_settings_convar.h"
#include "source2/panorama/panel2d.h"

#include "source2/client_settings.h"

namespace panorama {
class CLabel;
class CSlider : public CPanel2D {
public:
    virtual void SetValue(float position); // src: guess - slot 79
};
}

class CDAC_UI_SettingsSlider : public panorama::CPanel2D, public CDAC_iConvarPanoramaSetter {
public:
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
};

// src: guess - client.dll:0x20d7b0, synchronize the slider with the bound setting.
void CDAC_UI_SettingsSlider::RefreshFromConVar() {
    float value;
    if (m_nSetting != UINT64_MAX) {
        switch (m_nSettingType) {
        case 1:
            value = static_cast<float>(*static_cast<const int*>(g_pClientSettings->GetValue(m_nSetting, 1, m_Slot)));
            break;
        case 5:
            value = *static_cast<const float*>(g_pClientSettings->GetValue(m_nSetting, 5, m_Slot));
            break;
        default:
            value = 0.0f;
            break;
        }
    } else if (m_ConVar.IsValid()) {
        value = m_ConVar.GetFloat();
    } else {
        value = 0.0f;
    }

    if (value < m_flMin) {
        value = m_flMin;
        if (m_bDisableIfOutOfRange) {
            m_pPanel->SetEnabled(false);
            m_bOutOfRange = true;
        }
    } else if (value > m_flMax) {
        value = m_flMax;
        if (m_bDisableIfOutOfRange) {
            m_pPanel->SetEnabled(false);
            m_bOutOfRange = true;
        }
    } else {
        m_bOutOfRange = false;
    }

    float position = (value - m_flMin) / (m_flMax - m_flMin);
    if (m_bInvert)
        position = 1.0f - position;
    m_pSlider->SetValue(position);
}
