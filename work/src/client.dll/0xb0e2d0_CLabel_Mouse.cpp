// src: RTTI .?AVCLabel@panorama@@ (vtable client.dll:0xcc0520 slots 14 and 19); str "Clabel::OnMouseMove", "PanoramaUI".
// Area panorama: --toolset 14.29.30148 --profile valve, /Ob3 /fp:fast.
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/panorama_panel2d.h"
#include "source2/tier0/vprof.h"
#include "include/panorama_style_text_layout.h"

namespace panorama {

// client.dll:0xb0e2d0
bool CLabel::OnMouseButtonDown(const MouseData_t& code) {
    m_pMouseDownRange = m_pHoverRange;
    if (code.m_nButton == 0) {
        m_bMouseDown = true;
        m_nSelectionStart = -1;
        m_nSelectionEnd = -1;
        if (m_bAllowTextSelection) {
            float flWidth = m_pPanel->GetActualLayoutWidth();
            float flHeight = m_pPanel->GetActualRenderHeight();
            float flLeft, flTop, flRight, flBottom;
            m_pPanel->AccessIUIStyle()->GetPaddingAndBorder(flWidth, flHeight, false, &flLeft, &flTop, &flRight, &flBottom);
            IUITextLayout* pTextLayout = GetTextLayout();
            if (pTextLayout) {
                float flPointX = m_flMouseX - m_pPanel->GetScrollOffsetX() - flLeft;
                float flPointY = m_flMouseY - m_pPanel->GetScrollOffsetY() - flTop;
                Vector2D point;
                point.x = flPointX;
                point.y = flPointY;
                uint32_t nIndex = 0;
                bool bTrailing = false;
                bool bInside = false;
                pTextLayout->HitTestPoint(point, &nIndex, &bTrailing, &bInside);
                if (bTrailing && nIndex < m_Text->GetCharCount())
                    ++nIndex;
                m_nSelectionStart = nIndex;
                m_bSelectionDirty = true;
                m_pPanel->InvalidatePosition();
            }
        }
        if (m_pPanel->BHasKeyFocus())
            return true;
    }
    return CPanel2D::OnMouseButtonDown(code);
}

// client.dll:0xb0e9d0
void CLabel::OnMouseMove(float x, float y) {
    if ((int)m_flMouseX == (int)x && (int)m_flMouseY == (int)y)
        return;

    VPROF_BUDGET("Clabel::OnMouseMove", "PanoramaUI");
    m_flMouseX = x;
    m_flMouseY = y;
    if (!m_bMouseDown) {
        int nRange = FindRangeAtPoint(x, y);
        LabelTextRange_t* pRange = nRange == -1 ? nullptr : &m_vecRanges[nRange];
        if (pRange != m_pHoverRange) {
            if (m_pHoverRange) {
                m_pHoverRange->m_unFlags &= ~1u;
                FireRangeEvent(m_pvecMouseOutEvents, m_pHoverRange->m_nMouseOutEvent);
            }
            if (m_pPanel->BHasHoverStyle()) {
                if (pRange) {
                    pRange->m_unFlags |= 1u;
                    FireRangeEvent(m_pvecMouseOverEvents, pRange->m_nMouseOverEvent);
                }
            } else {
                pRange = nullptr;
            }
            m_pHoverRange = pRange;
            OnRangeStyleChanged();
        }
    } else if (m_bAllowTextSelection) {
        float flWidth = m_pPanel->GetActualLayoutWidth();
        float flHeight = m_pPanel->GetActualRenderHeight();
        float flLeft, flTop, flRight, flBottom;
        m_pPanel->AccessIUIStyle()->GetPaddingAndBorder(flWidth, flHeight, false, &flLeft, &flTop, &flRight, &flBottom);
        IUITextLayout* pTextLayout = GetTextLayout();
        if (pTextLayout) {
            float flPointX = m_flMouseX - m_pPanel->GetScrollOffsetX() - flLeft;
            float flPointY = m_flMouseY - m_pPanel->GetScrollOffsetY() - flTop;
            Vector2D point;
            point.x = flPointX;
            point.y = flPointY;
            uint32_t nIndex = 0;
            bool bTrailing = false;
            bool bInside = false;
            pTextLayout->HitTestPoint(point, &nIndex, &bTrailing, &bInside);
            if (bTrailing && nIndex < m_Text->GetCharCount())
                ++nIndex;
            if ((int)nIndex > m_nSelectionStart) {
                m_nSelectionEnd = nIndex;
                m_bSelectionDirty = true;
                SetRepaint(0);
            } else {
                if (m_nSelectionEnd == -1) {
                    m_nSelectionEnd = m_nSelectionStart;
                    m_bSelectionDirty = true;
                    SetRepaint(0);
                }
                if (m_nSelectionStart != (int)nIndex) {
                    m_nSelectionEnd = nIndex;
                    m_bSelectionDirty = true;
                    SetRepaint(0);
                }
            }
        }
    }
}

} // namespace panorama
