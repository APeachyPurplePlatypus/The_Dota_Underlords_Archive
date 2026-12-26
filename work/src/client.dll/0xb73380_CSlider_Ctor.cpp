// src: RTTI (.?AVCSlider@panorama@@ in client.dll, vtable 0xcd29f0)
// Reconstructed panorama::CSlider::CSlider (client.dll:0xb73380, 576 B).
// Area recipe: panorama (14.29.30148 valve /Ob3 /fp:fast).

#include "source2/panorama/iuiengine.h"
#include "source2/panorama/iuipanel.h"
#include "source2/panorama/panel2d.h"

namespace panorama {

extern CPanoramaSymbol g_symSlider;     // src: client.dll:0x104cf54
extern CPanoramaSymbol g_symSliderEvtA; // src: client.dll:0x104c120
extern CPanoramaSymbol g_symSliderEvtB; // src: client.dll:0x104c124
extern CPanoramaSymbol g_symSliderEvtC; // src: client.dll:0x104c148
extern CPanoramaSymbol g_symSliderEvtD; // src: client.dll:0x104c1a4

class CSlider : public CPanel2D {
public:
    CSlider(CPanel2D* pParent, const char* pchPanelID);
    ~CSlider() override;

    bool OnSliderEventA(void* pEvent); // src: guess - client.dll:0xb744d0
    bool OnSliderEventB(void* pEvent); // src: guess - client.dll:0xb74570
    bool OnSliderEventC(void* pEvent); // src: guess - client.dll:0xb74690
    bool OnSliderEventD(void* pEvent); // src: guess - client.dll:0xb74610

    CPanel2D* m_pThumb;              // +0x20
    CPanel2D* m_pTrack;              // +0x28
    CPanel2D* m_pTrackProgress;      // +0x30
    CPanel2D* m_pDefault;            // +0x38
    float m_flMin;                   // +0x40
    float m_flMax;                   // +0x44
    float m_flValue;                 // +0x48
    float m_flDisplayValue;          // +0x4c
    float m_flField50;               // +0x50
    float m_flIncrement;             // +0x54
    void* m_pField58;                // +0x58
    void* m_pField60;                // +0x60
    void* m_pField68;                // +0x68
};
static_assert(sizeof(CSlider) == 0x70, "CSlider size");

// client.dll:0xb73380 (576 B)
CSlider::CSlider(CPanel2D* pParent, const char* pchPanelID)
    : CPanel2D(pParent, pchPanelID),
      m_flValue(0.5f),
      m_flDisplayValue(0.0f) {
    m_flMin = 0.0f;
    m_flMax = 1.0f;
    m_flIncrement = 0.1f;
    m_pField58 = nullptr;
    m_pField68 = nullptr;
    m_pField60 = nullptr;
    m_pTrack = new CPanel2D(this, "SliderTrack");
    m_pTrackProgress = new CPanel2D(this, "SliderTrackProgress");
    m_pThumb = new CPanel2D(this, "SliderThumb");
    m_pDefault = new CPanel2D(this, "SliderDefault");

    m_pPanel->SetAcceptsFocus(true);
    m_pPanel->SetMouseTracking(true);

    if (!UIEngine()->HaveEventHandlersRegisteredForType(g_symSlider)) {
        if (UIEngine()) {
            UIEngine()->RegisterEventHandler(
                g_symSliderEvtA, this, UtlMakeDelegate(this, &CSlider::OnSliderEventA));
        }
        if (UIEngine()) {
            UIEngine()->RegisterEventHandler(
                g_symSliderEvtB, this, UtlMakeDelegate(this, &CSlider::OnSliderEventB));
        }
        if (UIEngine()) {
            UIEngine()->RegisterEventHandler(
                g_symSliderEvtC, this, UtlMakeDelegate(this, &CSlider::OnSliderEventC));
        }
        if (UIEngine()) {
            UIEngine()->RegisterEventHandler(
                g_symSliderEvtD, this, UtlMakeDelegate(this, &CSlider::OnSliderEventD));
        }
    }
}

} // namespace panorama
