// src: RTTI (.?AVCPanel2D@panoramaGetVerticalScrollBar, vtable slots 61..64); str "onmoveup", "onmovedown", "onmoveleft", "onmoveright",
//      "focus_change_fail". The arrow keys: scroll a parent that has a scroll bar, else run the script of the layout, else
//      move the focus. guess: the helper names.
// Area panorama: --toolset 14.29.30148 --profile valve, /Ob3 /fp:fast.
#define SOURCE2_NO_GLOBAL_NEW
#include <xmmintrin.h>
#include "source2/panorama_panel2d.h"
#include "source2/panorama/iuisoundsystem.h"
#include "source2/panorama/iuiwindow.h"
#include "include/panorama_style_text_layout.h"

namespace panorama {

const float k_flScrollStep = 100.0f;

// guess: names. The bits of a focus move.
const EFocusMoveDirection k_eFocusMove_Right = static_cast<EFocusMoveDirection>(0x04);
const EFocusMoveDirection k_eFocusMove_Left = static_cast<EFocusMoveDirection>(0x08);
const EFocusMoveDirection k_eFocusMove_Down = static_cast<EFocusMoveDirection>(0x10);
const EFocusMoveDirection k_eFocusMove_Up = static_cast<EFocusMoveDirection>(0x20);

// src: public SDK mathlib/mathlib.h
inline float RemapValClamped(float val, float A, float B, float C, float D) {
    float cVal = (val - A) / (B - A);
    cVal = cVal < 0.0f ? 0.0f : cVal;
    cVal = cVal > 1.0f ? 1.0f : cVal;
    return C + (D - C) * cVal;
}

// The sound gets quieter while the key repeats.
inline void PlayFocusFailSound(int nRepeats, float flPan, float flMaxRepeats, float flMinVolume) {
    UIEngine()->UISoundSystem()->PlaySound("focus_change_fail", 2, RemapValClamped(nRepeats, 0.0f, flMaxRepeats, 1.0f, flMinVolume), flPan, 1.0f);
}

// The space between the edges of a panel and its content, for the size of another panel.
inline void GetPadding(CPanel2D* pPanel, CPanel2D* pSizePanel, float* pflLeft, float* pflTop, float* pflRight, float* pflBottom) {
    pPanel->m_pPanel->AccessIUIStyle()->GetPaddingAndBorder(pSizePanel->m_pPanel->GetActualLayoutWidth(), pSizePanel->m_pPanel->GetActualLayoutHeight(),
                                                            false, pflLeft, pflTop, pflRight, pflBottom);
}

// client.dll:0xafded0
void CPanel2D::ScrollHorizontally(float flDelta, bool bImmediate) {
    if (IUIScrollBar* pScrollBar = UIPanel()->GetHorizontalScrollBar())
        pScrollBar->SetScrollPosition(pScrollBar->GetScrollPos() + flDelta, bImmediate);
}

// client.dll:0xafe250. IUIPanel slot 322 is the bar of the vertical direction here, slot 323 that of the horizontal one.
void CPanel2D::ScrollVertically(float flDelta, bool bImmediate) {
    if (IUIScrollBar* pScrollBar = UIPanel()->GetVerticalScrollBar())
        pScrollBar->SetScrollPosition(pScrollBar->GetScrollPos() + flDelta, bImmediate);
}

// client.dll:0xafc3a0
bool CPanel2D::OnMoveDown(int nRepeats) {
    static CPanoramaSymbol s_symMove("onmovedown");

    float flPadLeft, flPadTop, flPadRight, flPadBottom;
    GetPadding(this, this, &flPadLeft, &flPadTop, &flPadRight, &flPadBottom);
    float flLeft = flPadLeft;
    float flRight = m_pPanel->GetActualLayoutWidth() + flPadRight;
    float flTop = flPadTop;
    float flBottom = m_pPanel->GetActualLayoutHeight() + flPadBottom;

    CPanel2D* pPanel = this;
    while (pPanel) {
        IUIScrollBar* pScrollBar = pPanel->UIPanel()->GetVerticalScrollBar();
        if (pScrollBar) {
            if (flBottom > pScrollBar->GetScrollPos() + pScrollBar->GetWindowSize() && flTop <= pScrollBar->GetScrollPos() &&
                pScrollBar->GetScrollPos() + pScrollBar->GetWindowSize() < pScrollBar->GetRangeMax()) {
                pPanel->ScrollVertically(k_flScrollStep, false);
                return true;
            }
            break;
        }
        flLeft += pPanel->UIPanel()->GetActualXOffset();
        flRight += pPanel->UIPanel()->GetActualXOffset();
        flTop += pPanel->UIPanel()->GetActualYOffset();
        flBottom += pPanel->UIPanel()->GetActualYOffset();
        pPanel = pPanel->GetParentClient();
        if (pPanel) {
            GetPadding(pPanel, this, &flPadLeft, &flPadTop, &flPadRight, &flPadBottom);
            flLeft -= flPadLeft;
            flRight -= flPadLeft;
            flTop -= flPadTop;
            flBottom -= flPadTop;
        }
    }

    if (m_pPanel->GetSelectionPosVerticalBoundary() && nRepeats > 0) {
        UIEngine()->UISoundSystem()->PlaySound("focus_change_fail", 2, RemapValClamped(nRepeats, 0.0f, 6.0f, 1.0f, 0.4f), 0.5f, 1.0f);
        return true;
    }

    if (m_pPanel->IsPanelEventSet(s_symMove)) {
        m_pPanel->DispatchPanelEvent(s_symMove);
        UIPanel()->PlayFocusChangeSound(nRepeats, 0.5f);
        return true;
    }

    if (GetParentClient()) {
        float flX = m_pPanel->GetSelectionPositionX();
        float flY = m_pPanel->GetSelectionPositionY();
        float flTabIndex = m_pPanel->GetTabIndex();
        if (GetParentClient()->m_pPanel->SetFocusToNextPanel(nRepeats, k_eFocusMove_Down, false, flTabIndex, flX, flY, flX, flY)) {
            UIPanel()->PlayFocusChangeSound(nRepeats, 0.5f);
            return true;
        }
    } else if (m_pPanel->GetParentWindow() && !m_pPanel->GetParentWindow()->Unk_65(k_eFocusMove_Down)) {
        UIEngine()->UISoundSystem()->PlaySound("focus_change_fail", 2, RemapValClamped(nRepeats, 0.0f, 6.0f, 1.0f, 0.4f), 0.5f, 1.0f);
    }
    return false;
}

// client.dll:0xafc910
bool CPanel2D::OnMoveLeft(int nRepeats) {
    static CPanoramaSymbol s_symMove("onmoveleft");

    float flPadLeft, flPadTop, flPadRight, flPadBottom;
    GetPadding(this, this, &flPadLeft, &flPadTop, &flPadRight, &flPadBottom);
    float flLeft = flPadLeft;
    float flRight = m_pPanel->GetActualLayoutWidth() + flPadRight;
    float flTop = flPadTop;
    float flBottom = m_pPanel->GetActualLayoutHeight() + flPadBottom;

    CPanel2D* pPanel = this;
    while (pPanel) {
        IUIScrollBar* pScrollBar = pPanel->UIPanel()->GetHorizontalScrollBar();
        if (pScrollBar) {
            if (flLeft < pScrollBar->GetScrollPos() && flRight > pScrollBar->GetScrollPos() && pScrollBar->GetScrollPos() > 0.0f) {
                pPanel->ScrollHorizontally(-k_flScrollStep, false);
                return true;
            }
            break;
        }
        flLeft += pPanel->UIPanel()->GetActualXOffset();
        flRight += pPanel->UIPanel()->GetActualXOffset();
        flTop += pPanel->UIPanel()->GetActualYOffset();
        flBottom += pPanel->UIPanel()->GetActualYOffset();
        pPanel = pPanel->GetParentClient();
        if (pPanel) {
            GetPadding(pPanel, this, &flPadLeft, &flPadTop, &flPadRight, &flPadBottom);
            flLeft -= flPadLeft;
            flRight -= flPadLeft;
            flTop -= flPadTop;
            flBottom -= flPadTop;
        }
    }

    if (m_pPanel->GetSelectionPosHorizontalBoundary() && nRepeats > 0) {
        UIEngine()->UISoundSystem()->PlaySound("focus_change_fail", 2, RemapValClamped(nRepeats, 0.0f, 6.0f, 1.0f, 0.4f), 0.5f, 1.0f);
        return true;
    }

    if (m_pPanel->IsPanelEventSet(s_symMove)) {
        m_pPanel->DispatchPanelEvent(s_symMove);
        UIPanel()->PlayFocusChangeSound(nRepeats, 0.5f);
        return true;
    }

    if (GetParentClient()) {
        float flX = m_pPanel->GetSelectionPositionX();
        float flY = m_pPanel->GetSelectionPositionY();
        CPanelPtr<IUIPanel> hThis; // the focus change may delete this panel
        hThis = UIPanel();
        float flTabIndex = m_pPanel->GetTabIndex();
        if (GetParentClient()->m_pPanel->SetFocusToNextPanel(nRepeats, k_eFocusMove_Left, false, flTabIndex, flX, flY, flX, flY)) {
            if (IUIPanel* pUIPanel = hThis.Get())
                pUIPanel->PlayFocusChangeSound(nRepeats, 0.2f);
            return true;
        }
    } else if (m_pPanel->GetParentWindow() && !m_pPanel->GetParentWindow()->Unk_65(k_eFocusMove_Left)) {
        UIEngine()->UISoundSystem()->PlaySound("focus_change_fail", 2, RemapValClamped(nRepeats, 0.0f, 6.0f, 1.0f, 0.4f), 0.5f, 1.0f);
    }
    return false;
}

// client.dll:0xafcef0
bool CPanel2D::OnMoveRight(int nRepeats) {
    static CPanoramaSymbol s_symMove("onmoveright");

    float flPadLeft, flPadTop, flPadRight, flPadBottom;
    GetPadding(this, this, &flPadLeft, &flPadTop, &flPadRight, &flPadBottom);
    float flLeft = flPadLeft;
    float flRight = m_pPanel->GetActualLayoutWidth() + flPadRight;
    float flTop = flPadTop;
    float flBottom = m_pPanel->GetActualLayoutHeight() + flPadBottom;

    CPanel2D* pPanel = this;
    while (pPanel) {
        IUIScrollBar* pScrollBar = pPanel->UIPanel()->GetHorizontalScrollBar();
        if (pScrollBar) {
            if (flRight > pScrollBar->GetScrollPos() + pScrollBar->GetWindowSize() && flLeft <= pScrollBar->GetScrollPos() &&
                pScrollBar->GetScrollPos() + pScrollBar->GetWindowSize() < pScrollBar->GetRangeMax()) {
                pPanel->ScrollHorizontally(k_flScrollStep, false);
                return true;
            }
            break;
        }
        flLeft += pPanel->UIPanel()->GetActualXOffset();
        flRight += pPanel->UIPanel()->GetActualXOffset();
        flTop += pPanel->UIPanel()->GetActualYOffset();
        flBottom += pPanel->UIPanel()->GetActualYOffset();
        pPanel = pPanel->GetParentClient();
        if (pPanel) {
            GetPadding(pPanel, this, &flPadLeft, &flPadTop, &flPadRight, &flPadBottom);
            flLeft -= flPadLeft;
            flRight -= flPadLeft;
            flTop -= flPadTop;
            flBottom -= flPadTop;
        }
    }

    if (m_pPanel->GetSelectionPosHorizontalBoundary() && nRepeats > 0) {
        PlayFocusFailSound(nRepeats, 0.8f, 4.0f, 0.6f);
        return true;
    }

    if (m_pPanel->IsPanelEventSet(s_symMove)) {
        m_pPanel->DispatchPanelEvent(s_symMove);
        UIPanel()->PlayFocusChangeSound(nRepeats, 0.5f);
        return true;
    }

    if (GetParentClient()) {
        float flX = m_pPanel->GetSelectionPositionX();
        float flY = m_pPanel->GetSelectionPositionY();
        CPanelPtr<IUIPanel> hThis; // the focus change may delete this panel
        hThis = UIPanel();
        float flTabIndex = m_pPanel->GetTabIndex();
        if (GetParentClient()->m_pPanel->SetFocusToNextPanel(nRepeats, k_eFocusMove_Right, false, flTabIndex, flX, flY, flX, flY)) {
            if (IUIPanel* pUIPanel = hThis.Get())
                pUIPanel->PlayFocusChangeSound(nRepeats, 0.8f);
            return true;
        }
    } else if (m_pPanel->GetParentWindow() && !m_pPanel->GetParentWindow()->Unk_65(k_eFocusMove_Right)) {
        UIEngine()->UISoundSystem()->PlaySound("focus_change_fail", 2, RemapValClamped(nRepeats, 0.0f, 6.0f, 1.0f, 0.4f), 0.5f, 1.0f);
    }
    return false;
}

// client.dll:0xafd500
bool CPanel2D::OnMoveUp(int nRepeats) {
    static CPanoramaSymbol s_symMove("onmoveup");

    float flPadLeft, flPadTop, flPadRight, flPadBottom;
    GetPadding(this, this, &flPadLeft, &flPadTop, &flPadRight, &flPadBottom);
    float flLeft = flPadLeft;
    float flRight = m_pPanel->GetActualLayoutWidth() + flPadRight;
    float flTop = flPadTop;
    float flBottom = m_pPanel->GetActualLayoutHeight() + flPadBottom;

    CPanel2D* pPanel = this;
    while (pPanel) {
        IUIScrollBar* pScrollBar = pPanel->UIPanel()->GetVerticalScrollBar();
        if (pScrollBar) {
            if (flTop < pScrollBar->GetScrollPos() && flBottom > pScrollBar->GetScrollPos() && pScrollBar->GetScrollPos() > 0.0f) {
                pPanel->ScrollVertically(-k_flScrollStep, false);
                return true;
            }
            break;
        }
        flLeft += pPanel->UIPanel()->GetActualXOffset();
        flRight += pPanel->UIPanel()->GetActualXOffset();
        flTop += pPanel->UIPanel()->GetActualYOffset();
        flBottom += pPanel->UIPanel()->GetActualYOffset();
        pPanel = pPanel->GetParentClient();
        if (pPanel) {
            GetPadding(pPanel, this, &flPadLeft, &flPadTop, &flPadRight, &flPadBottom);
            flLeft -= flPadLeft;
            flRight -= flPadLeft;
            flTop -= flPadTop;
            flBottom -= flPadTop;
        }
    }

    if (m_pPanel->GetSelectionPosVerticalBoundary() && nRepeats > 0) {
        UIEngine()->UISoundSystem()->PlaySound("focus_change_fail", 2, RemapValClamped(nRepeats, 0.0f, 6.0f, 1.0f, 0.4f), 0.5f, 1.0f);
        return true;
    }

    if (m_pPanel->IsPanelEventSet(s_symMove)) {
        m_pPanel->DispatchPanelEvent(s_symMove);
        UIPanel()->PlayFocusChangeSound(nRepeats, 0.5f);
        return true;
    }

    if (GetParentClient()) {
        float flX = m_pPanel->GetSelectionPositionX();
        float flY = m_pPanel->GetSelectionPositionY();
        float flTabIndex = m_pPanel->GetTabIndex();
        if (GetParentClient()->m_pPanel->SetFocusToNextPanel(nRepeats, k_eFocusMove_Up, false, flTabIndex, flX, flY, flX, flY)) {
            UIPanel()->PlayFocusChangeSound(nRepeats, 0.5f);
            return true;
        }
    } else if (m_pPanel->GetParentWindow() && !m_pPanel->GetParentWindow()->Unk_65(k_eFocusMove_Up)) {
        UIEngine()->UISoundSystem()->PlaySound("focus_change_fail", 2, RemapValClamped(nRepeats, 0.0f, 6.0f, 1.0f, 0.4f), 0.5f, 1.0f);
    }
    return false;
}

} // namespace panorama
