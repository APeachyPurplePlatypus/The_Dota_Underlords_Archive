// src: RTTI - CSlider and CSlottedSlider share slot 82 at client.dll:0xb74970.
#define SOURCE2_NO_GLOBAL_NEW
#include "include/panorama_dispatch_event.h"

namespace panorama {

// src: str - "SliderFocusChanged" registered at client.dll:0x06feb0.
struct SliderFocusChanged {
    static CPanoramaSymbol s_symEvent; // client.dll:0x104cf50
    static CUIEventType s_EventType;   // client.dll:0x104cf50

    static IUIEvent* MakeEvent(IUIPanelClient* pTarget, bool bFocused) {
        return new CUIPanelEvent1<bool>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, bFocused);
    }
};

class CSlider : public CPanel2D {
public:
    virtual void SetValue(float flValue);
    virtual void SetValueWithoutNotification(float flValue);
    virtual bool OnActivated(EPanelEventSource_t eSource);
    virtual bool CancelSelection();

    CPanel2D* m_pThumb;
    CPanel2D* m_pTrack;
    CPanel2D* m_pTrackProgress;
    CPanel2D* m_pDefault;
    float m_flMin;
    float m_flMax;
    float m_flDefaultValue;
    float m_flValue;
    float m_flValueBeforeSelection;
    float m_flIncrement;
    bool m_bRequireSelection;
    bool m_bDragging;
    bool m_bShowDefault;
    bool m_bTrackHover;
    float m_flLastTime;
    int m_eDirection;
    float m_flLastMouseX;
    float m_flLastMouseY;
    float m_flDragOffset;
};
static_assert(offsetof(CSlider, m_flValueBeforeSelection) == 0x50, "CSlider selection snapshot");
static_assert(sizeof(CSlider) == 0x70, "CSlider size");

// src: guess - OnActivated saves the value when selecting the slider at client.dll:0xb7486d.
bool CSlider::CancelSelection() {
    if (m_pPanel->IsSelected()) {
        SetValue(m_flValueBeforeSelection);
        m_pPanel->RemoveStyleFlag(k_EStyleFlagSelected);
        DispatchEvent(SliderFocusChanged(), this, false);
        return true;
    }
    return false;
}

} // namespace panorama
