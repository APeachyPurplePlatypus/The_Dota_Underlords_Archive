// src: RTTI (.?AVCSlottedSlider@panorama@@; client.dll:0xb75230, 377 B);
//      uses canonical source2/panorama/iuiengine.h, iuipanel.h, panel2d.h.
// guess: member and method names (CSlider / m_pThumb / GetValueFromMousePos / SetValue).
// Compiler: MSVC 14.29.30148 (--profile valve), flags /Ob3 /fp:fast.

#include "source2/panorama/iuiengine.h"
#include "source2/panorama/iuipanel.h"
#include "source2/panorama/panel2d.h"

namespace panorama {

class IUIWindow {
public:
    virtual void Unk_0() = 0;
    virtual void Unk_1() = 0;
    virtual void Unk_2() = 0;
    virtual void Unk_3() = 0;
    virtual void Unk_4() = 0;
    virtual IUIPanel* GetRootPanel() = 0; // slot 5 (+0x28)
};

class CSlider : public CPanel2D {
public:
    virtual void SetValue(float flValue); // slot 79 (+0x278)

    void OnMouseMove(float flX, float flY) override;       // src: client.dll:0xb75230 (377 B)
    float GetValueFromMousePos(float flX, float flY);      // src: client.dll:0xb73c40

    CPanel2D* GetParentClient(CPanel2D* pPanel) {
        IUIPanel* pParent = pPanel->m_pPanel->GetParent();
        return pParent ? static_cast<CPanel2D*>(pParent->ClientPtr()) : nullptr;
    }

    CPanel2D* m_pThumb;     // +0x20
    uint64_t m_nUnk28;      // +0x28
    uint64_t m_nUnk30;      // +0x30
    uint64_t m_nUnk38;      // +0x38
    uint64_t m_nUnk40;      // +0x40
    uint64_t m_nUnk48;      // +0x48
    uint64_t m_nUnk50;      // +0x50
    bool m_bUnk58;          // +0x58
    bool m_bDragging;       // +0x59
    bool m_bUnk5a;          // +0x5a
    bool m_bTrackHover;     // +0x5b
    float m_flLastTime;     // +0x5c
    float m_flUnk60;        // +0x60
    float m_flLastMouseX;   // +0x64
    float m_flLastMouseY;   // +0x68
    float m_flDragOffset;   // +0x6c
};
static_assert(offsetof(CSlider, m_bDragging) == 0x59, "CSlider::m_bDragging");
static_assert(offsetof(CSlider, m_bTrackHover) == 0x5b, "CSlider::m_bTrackHover");
static_assert(offsetof(CSlider, m_flLastTime) == 0x5c, "CSlider::m_flLastTime");
static_assert(offsetof(CSlider, m_flLastMouseX) == 0x64, "CSlider::m_flLastMouseX");
static_assert(offsetof(CSlider, m_flLastMouseY) == 0x68, "CSlider::m_flLastMouseY");
static_assert(offsetof(CSlider, m_flDragOffset) == 0x6c, "CSlider::m_flDragOffset");

void CSlider::OnMouseMove(float flX, float flY) {
    m_flLastMouseY = flY;
    m_flLastMouseX = flX;

    IUIPanel* pWinRoot = reinterpret_cast<IUIPanel*>(m_pPanel->GetParentWindow()->GetRootPanel()->GetParentWindow());
    CPanel2D* pHovered = pWinRoot ? static_cast<CPanel2D*>(pWinRoot->ClientPtr()) : nullptr;

    if (pHovered == m_pThumb && (g_pUIEngine->GetCurrentFrameTime() - m_flLastTime) < 0.25) {
        return;
    }

    if (!m_bDragging) {
        if (m_bTrackHover && pHovered && (g_pUIEngine->GetCurrentFrameTime() - m_flLastTime) > 0.25) {
            for (CPanel2D* pCur = pHovered; pCur; pCur = GetParentClient(pCur)) {
                if (GetParentClient(pCur) == this) {
                    float flVal = GetValueFromMousePos(flX, flY) + m_flDragOffset;
                    SetValue(flVal);
                    m_bDragging = true;
                    break;
                }
            }
        }
        return;
    }

    float flVal = GetValueFromMousePos(flX, flY) + m_flDragOffset;
    SetValue(flVal);
}

} // namespace panorama
