// src: RTTI (.?AVCDAC_UI_SettingsSlider@@, vtable client.dll:0xd50af8, secondary CDAC_iConvarPanoramaSetter
//      vtable client.dll:0xd50ad0, factory client.dll:0x20cd90, 461 B);
//      str "file://{resources}/layout/popups/settings_slider.xml", "Title", "Value", "Slider"
#define SOURCE2_NO_GLOBAL_DELETE // the deleting destructors call the sized operator delete (client.dll:0xacbeb0)
#define PANORAMA_GAME_INLINE_NEW
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include "source2/tier0_memalloc.h"
#include "source2/panorama/panel2d.h"
#include "source2/panorama/iuipanel.h"
#include "source2/panorama/iuiengine.h"

namespace panorama {

// src: client.dll:0x104cf48 (SliderValueChanged)
extern CPanoramaSymbol g_Event_SliderValueChanged;

class CLabel;
class CSlider;

} // namespace panorama

// src: public tier1/convar.h ConVarRef(const char*, bool) (client.dll:0xbf9760)
// Declared locally because shared tier1/convar.h currently declares only the 1-arg ctor.
class CSettingsConVarRef {
public:
    CSettingsConVarRef(const char* pName, bool bIgnoreMissing); // src: client.dll:0xbf9760
    ~CSettingsConVarRef();                                      // src: client.dll:0xbf98e0

    void* m_pConVar;      // +0x00
    void* m_pConVarState; // +0x08
};
static_assert(sizeof(CSettingsConVarRef) == 0x10, "CSettingsConVarRef size");

// src: RTTI .?AVCDAC_iConvarPanoramaSetter@@ (secondary vtable client.dll:0xd50ad0)
class CDAC_iConvarPanoramaSetter {
public:
    virtual void RefreshFromConVar() = 0;
    virtual CSettingsConVarRef* GetConVarRef() = 0;
    virtual uint64_t GetSettingHandle() const = 0;
    virtual int GetSettingSlot() const = 0;
};

struct CSplitScreenSlot {
    CSplitScreenSlot(int nSlot) : m_Data(nSlot) {}
    int m_Data;
};

// src: RTTI .?AVCDAC_UI_SettingsSlider@@ (sizeof 0x78, vtable client.dll:0xd50af8, secondary 0xd50ad0)
class CDAC_UI_SettingsSlider : public panorama::CPanel2D, public CDAC_iConvarPanoramaSetter {
public:
    CDAC_UI_SettingsSlider(panorama::CPanel2D* pParent, const char* pchPanelID);
    ~CDAC_UI_SettingsSlider() override {}

    void RefreshFromConVar() override;
    CSettingsConVarRef* GetConVarRef() override;
    uint64_t GetSettingHandle() const override;
    int GetSettingSlot() const override;

    // src: guess - OnSliderValueChanged handler (client.dll:0x20d4b0)
    bool OnSliderValueChanged();

    panorama::CLabel* m_pTitle;      // +0x28
    panorama::CLabel* m_pValueLabel; // +0x30
    panorama::CSlider* m_pSlider;    // +0x38
    CSettingsConVarRef m_ConVar;     // +0x40
    uint64_t m_nSetting;             // +0x50
    int m_nSettingType;              // +0x58
    CSplitScreenSlot m_Slot;         // +0x5c
    float m_flMin;                   // +0x60
    float m_flMax;                   // +0x64
    float m_flMinDisplayPercentage;  // +0x68
    float m_flValue100Percent;       // +0x6c
    bool m_bPercentage;              // +0x70
    bool m_bInvert;                  // +0x71
    bool m_bDisableIfOutOfRange;     // +0x72
    bool m_bOutOfRange;              // +0x73
    int32_t m_nDisplayPrecision;     // +0x74 (clamped 0..16 in 0x20cfc0)
};
static_assert(offsetof(CDAC_UI_SettingsSlider, m_pTitle) == 0x28, "m_pTitle");
static_assert(offsetof(CDAC_UI_SettingsSlider, m_ConVar) == 0x40, "m_ConVar");
static_assert(offsetof(CDAC_UI_SettingsSlider, m_nSetting) == 0x50, "m_nSetting");
static_assert(offsetof(CDAC_UI_SettingsSlider, m_nSettingType) == 0x58, "m_nSettingType");
static_assert(offsetof(CDAC_UI_SettingsSlider, m_Slot) == 0x5c, "m_Slot");
static_assert(offsetof(CDAC_UI_SettingsSlider, m_flMin) == 0x60, "m_flMin");
static_assert(offsetof(CDAC_UI_SettingsSlider, m_flMax) == 0x64, "m_flMax");
static_assert(offsetof(CDAC_UI_SettingsSlider, m_flMinDisplayPercentage) == 0x68, "m_flMinDisplayPercentage");
static_assert(offsetof(CDAC_UI_SettingsSlider, m_bPercentage) == 0x70, "m_bPercentage");
static_assert(sizeof(CDAC_UI_SettingsSlider) == 0x78, "CDAC_UI_SettingsSlider size");

// src: FastDelegate multiple-inheritance this-adjuster (client.dll:0x074420)
extern void* AdjustDelegateThis(void* pThis);

// src: RTTI .?AVCDAC_UI_SettingsSlider@@ (inlined into factory client.dll:0x20cd90)
CDAC_UI_SettingsSlider::CDAC_UI_SettingsSlider(panorama::CPanel2D* pParent, const char* pchPanelID)
    : panorama::CPanel2D(pParent, pchPanelID)
    , m_ConVar("", true)
    , m_nSetting(UINT64_MAX)
    , m_nSettingType(-1)
    , m_Slot(-1)
{
    m_pPanel->BLoadLayout("file://{resources}/layout/popups/settings_slider.xml", false, false);
    m_pTitle = reinterpret_cast<panorama::CLabel*>(FindChildInLayoutFile("Title"));
    m_pValueLabel = reinterpret_cast<panorama::CLabel*>(FindChildInLayoutFile("Value"));
    m_pSlider = reinterpret_cast<panorama::CSlider*>(FindChildInLayoutFile("Slider"));
    m_flMin = static_cast<float>(atof(""));
    m_flMax = static_cast<float>(atof(""));
    m_flMinDisplayPercentage = 0.0f;
    m_flValue100Percent = 0.0f;
    m_bPercentage = false;
    m_bInvert = false;
    m_bDisableIfOutOfRange = false;
    m_bOutOfRange = false;
    m_nDisplayPrecision = 0;
    if (panorama::IUIEngine* pUI = panorama::UIEngine()) {
        union {
            bool (CDAC_UI_SettingsSlider::*m_pfnBound)();
            void* m_pfnCode;
        } cast;
        cast.m_pfnBound = &CDAC_UI_SettingsSlider::OnSliderValueChanged;
        panorama::CUtlAbstractDelegate del(AdjustDelegateThis(this), cast.m_pfnCode);
        pUI->RegisterEventHandler(panorama::g_Event_SliderValueChanged, this, del);
    }
}

// src: guess - panel factory generated by registration macro for CDAC_UI_SettingsSlider
// client.dll:0x20cd90
panorama::CPanel2D* CreatePanel_CDAC_UI_SettingsSlider(const char* pchPanelID, panorama::IUIPanel* pParent) {
    return new CDAC_UI_SettingsSlider(
        pParent ? static_cast<panorama::CPanel2D*>(pParent->ClientPtr()) : nullptr,
        pchPanelID);
}
