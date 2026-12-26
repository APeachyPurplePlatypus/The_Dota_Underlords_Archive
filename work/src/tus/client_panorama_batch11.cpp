// Reconstructed Source 2 panorama batch 11 (gem-w1, r5)
// Canonical recipe: MSVC 14.29.30148 --profile valve -- /Ob3 /fp:fast /Iwork/include

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>

#include "source2/panorama_panel2d.h"

namespace panorama {

class IScrollBarSlotView {
public:
    virtual void v00();
    virtual void v01();
    virtual void OnScrollBarStateChanged(bool bA, bool bB); // slot 2 (+0x10)
    virtual void SetRange(float flMin, float flMax);
    virtual void SetWindowSize(float flSize);
};

class CScrollBarView : public CPanel2D, public IScrollBarSlotView {
public:
    uint64_t m_nScrollState28; // +0x28
    uint64_t m_nScrollState30; // +0x30
    float m_flRangeMin;        // +0x38 (+0x18 from IScrollBarSlotView)
    float m_flRangeMax;        // +0x3c (+0x1c from IScrollBarSlotView)
    float m_flWindowSize;      // +0x40 (+0x20 from IScrollBarSlotView)

    CPanel2D* GetParentPanel() {
        IUIPanel* pParent = m_pPanel->GetParent();
        return pParent ? static_cast<CPanel2D*>(pParent->ClientPtr()) : nullptr;
    }

    void SetRange(float flMin, float flMax) override;
    void SetWindowSize(float flSize) override;
};

// src: RTTI (.?AVCScrollBar@panorama@@), client.dll:0xaff020 (129 B)
// guess: method name SetRange (updates range min/max on IUIScrollBar, invalidates parent position)
void CScrollBarView::SetRange(float flMin, float flMax) {
    if (m_flRangeMin != flMin || m_flRangeMax != flMax) {
        m_flRangeMin = flMin;
        m_flRangeMax = flMax;
        if (GetParentPanel()) {
            GetParentPanel()->m_pPanel->InvalidatePosition();
        }
        OnScrollBarStateChanged(false, true);
    }
}

// src: RTTI (.?AVCScrollBar@panorama@@), client.dll:0xaff0d0 (118 B)
// guess: method name SetWindowSize (updates window size on IUIScrollBar, invalidates parent position)
void CScrollBarView::SetWindowSize(float flSize) {
    if (m_flWindowSize != flSize) {
        m_flWindowSize = flSize;
        if (GetParentPanel()) {
            GetParentPanel()->m_pPanel->InvalidatePosition();
        }
        OnScrollBarStateChanged(false, true);
    }
}

} // namespace panorama
