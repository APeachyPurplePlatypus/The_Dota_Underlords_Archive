// src: RTTI (.?AVCVolumeSliderPopup@panorama@@, vtable client.dll:0xcceee0);
//      uses canonical source2/panorama/iuiengine.h, iuipanel.h, panel2d.h. (client.dll:0xb55a90, 211 B).
// Area recipe: panorama (14.29.30148 valve /Ob3 /fp:fast).

#define SOURCE2_NO_GLOBAL_NEW
#include "source2/panorama/iuiengine.h"
#include "source2/panorama/iuipanel.h"
#include "source2/panorama/panel2d.h"

namespace panorama {

extern CPanoramaSymbol g_symSliderValueChanged; // src: client.dll:0x104cf48

class CSlider : public CPanel2D {
public:
    CSlider(CPanel2D* pParent, bool bVertical); // src: client.dll:0xb73380
    static void* operator new(size_t nSize);

    void SetMin(float flMin) {
        m_flMin = flMin;
        m_pPanel->InvalidateSizeAndPosition();
    }
    void SetMax(float flMax) {
        m_flMax = flMax;
        m_pPanel->InvalidateSizeAndPosition();
    }
    void SetDisplayAsPercentage(bool bPct); // src: guess - client.dll:0xb755c0

    uintptr_t m_aReserved20[4]; // +0x20..+0x3f
    float m_flMin;              // +0x40
    float m_flMax;              // +0x44
    uintptr_t m_aReserved48[1]; // +0x48..+0x4f
    uint32_t m_nReserved50;     // +0x50
    float m_flIncrement;        // +0x54
    uintptr_t m_aReserved58[3]; // +0x58..+0x6f
};
static_assert(sizeof(CSlider) == 0x70, "CSlider size");
static_assert(offsetof(CSlider, m_flMin) == 0x40, "CSlider::m_flMin");
static_assert(offsetof(CSlider, m_flMax) == 0x44, "CSlider::m_flMax");
static_assert(offsetof(CSlider, m_flIncrement) == 0x54, "CSlider::m_flIncrement");

class CMoviePopupPanelBase : public CPanel2D {
public:
    CMoviePopupPanelBase(CPanel2D* pParent, const char* pchID);
    ~CMoviePopupPanelBase() override;
};

class CMovieControlPopupBase : public CMoviePopupPanelBase {
public:
    CMovieControlPopupBase(CPanel2D* pParent, const char* pchID); // src: client.dll:0xb54e50
    ~CMovieControlPopupBase() override;

    uintptr_t m_aReserved20[2]; // +0x20..+0x2f
    CPanel2D* m_pContentPanel;  // +0x30
};
static_assert(offsetof(CMovieControlPopupBase, m_pContentPanel) == 0x30, "CMovieControlPopupBase::m_pContentPanel");
static_assert(sizeof(CMovieControlPopupBase) == 0x38, "CMovieControlPopupBase size");

class CVolumeSliderPopup : public CMovieControlPopupBase {
public:
    CVolumeSliderPopup(CPanel2D* pParent, const char* pchID);
    bool OnSliderValueChanged(IUIPanel* pPanel, float flValue); // src: guess - client.dll:0xb59a70

    CSlider* m_pSlider; // +0x38
};
static_assert(offsetof(CVolumeSliderPopup, m_pSlider) == 0x38, "CVolumeSliderPopup::m_pSlider");

// client.dll:0xb55a90 (211 B)
CVolumeSliderPopup::CVolumeSliderPopup(CPanel2D* pParent, const char* pchID)
    : CMovieControlPopupBase(pParent, pchID) {
    m_pSlider = new CSlider(m_pContentPanel, false);
    m_pSlider->SetMin(0.0f);
    m_pSlider->SetMax(1.0f);
    m_pSlider->m_flIncrement = 0.05f;
    m_pSlider->SetDisplayAsPercentage(false);
    if (UIEngine()) {
        UIEngine()->RegisterEventHandler(
            g_symSliderValueChanged, this,
            UtlMakeDelegate(this, &CVolumeSliderPopup::OnSliderValueChanged));
    }
    m_pPanel->SetAcceptsInput(true);
}

} // namespace panorama
