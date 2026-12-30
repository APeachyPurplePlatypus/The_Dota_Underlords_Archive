// src: RTTI .?AVCLabel@panorama@@ (vtable client.dll:0xcc0520 slot 15 @ 0xb0e4c0),
//      RTTI .?AVCSimpleContextMenu@panorama@@ (vtable client.dll:0xcd11e0, ctor 0xb64890),
//      str "LabelRightClickContextMenu" @ 0xcc0940, "CopySelectedLabelText()" @ 0xcc0960,
//      "#UI_Label_CopySelected" @ 0xcc0978, "BrowserGoToURL( %s )" @ 0xcc0990,
//      "#UI_Label_OpenLinkInBrowser" @ 0xcc09a8, "CopyStringToClipboard( %s, #UI_Paste_URL )" @ 0xcc09c8,
//      "#UI_Label_CopyURLToClipboard" @ 0xcc09f8, "event:" @ 0xcc04e8, "javascript:" @ 0xcc04f0,
//      imp:tier0.dll!_V_strncmp.
// panorama::CLabel::OnMouseButtonUp (client.dll:0xb0e4c0, 1284 B across 3 chunks).
// Area panorama: --toolset 14.29.30148 --profile valve, /Ob3 /fp:fast /Iwork/include.
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/panorama_panel2d.h"
#include "source2/client_ui_context_menu.h"
#include "source2/panorama/dispatch_event.h"
#include "source2/tier1/fmtstr.h"
#include "include/panorama_style_text_layout.h"

extern "C" __declspec(dllimport) int _V_strncmp(const char* s1, const char* s2, int count);

namespace panorama {

struct BrowserGoToURL {
    static CPanoramaSymbol s_symEvent; // src: client.dll:0x104c340
    static CUIEventType s_EventType;   // src: client.dll:0x104c340

    static IUIEvent* MakeEvent(IUIPanelClient* pTarget, const char* pchURL) {
        return new CUIPanelEvent1<const char*>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, pchURL);
    }
};

// client.dll:0xb0e4c0 (1284 B)
bool CLabel::OnMouseButtonUp(const MouseData_t& code) {
    if (code.m_nButton == 1) {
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

            CSimpleContextMenu* pMenu = nullptr;
            int nMin = (m_nSelectionStart < m_nSelectionEnd) ? m_nSelectionStart : m_nSelectionEnd;
            int nMax = (m_nSelectionStart > m_nSelectionEnd) ? m_nSelectionStart : m_nSelectionEnd;
            if (nMin != -1 && nMax != -1 && (int)nIndex >= nMin && (int)nIndex < nMax) {
                pMenu = new CSimpleContextMenu(m_pPanel->GetParentWindow(), "LabelRightClickContextMenu", this);
                pMenu->AddMenuItem("#UI_Label_CopySelected", "CopySelectedLabelText()");
            } else if (m_pMouseDownRange && FireRangeEvent(m_pvecContextMenuEvents, m_pMouseDownRange->m_nContextMenuEvent)) {
                return true;
            }

            if (m_pMouseDownRange && m_pvecLinkEvents && m_pMouseDownRange->m_nLinkEvent != -1) {
                const char* pchURL = (*m_pvecLinkEvents)[m_pMouseDownRange->m_nLinkEvent].Get();
                if (_V_strncmp(pchURL, "event:", 6) != 0 && _V_strncmp(pchURL, "javascript:", 11) != 0) {
                    if (!pMenu) {
                        pMenu = new CSimpleContextMenu(m_pPanel->GetParentWindow(), "LabelRightClickContextMenu", this);
                    }
                    CFmtStr fmtOpen("BrowserGoToURL( %s )", pchURL);
                    pMenu->AddMenuItem("#UI_Label_OpenLinkInBrowser", fmtOpen);
                    CFmtStr fmtCopy("CopyStringToClipboard( %s, #UI_Paste_URL )", pchURL);
                    pMenu->AddMenuItem("#UI_Label_CopyURLToClipboard", fmtCopy);
                }
            }

            if (pMenu) {
                pMenu->m_pPanel->SetVisible(true);
                pMenu->m_pPanel->SetFocus();
                return true;
            }
        }
    } else if (code.m_nButton == 0) {
        m_bMouseDown = false;
        if (m_pTextLayout) {
            UIEngine()->FreeTextLayout(m_pTextLayout);
            m_pTextLayout = nullptr;
        }
        if (m_bAllowTextSelection && m_nSelectionEnd != -1 && m_nSelectionStart != -1)
            return CPanel2D::OnMouseButtonUp(code);

        if (m_nSelectionEnd == -1 || m_nSelectionStart == -1) {
            m_nSelectionStart = -1;
            m_nSelectionEnd = -1;
            m_bSelectionDirty = true;
        }

        if (m_pMouseDownRange && m_pHoverRange == m_pMouseDownRange && m_pvecLinkEvents && m_pMouseDownRange->m_nLinkEvent != -1) {
            if (!FireRangeEvent(m_pvecLinkEvents, m_pMouseDownRange->m_nLinkEvent)) {
                const char* pchURL = (*m_pvecLinkEvents)[m_pMouseDownRange->m_nLinkEvent].Get();
                DispatchEvent(BrowserGoToURL(), this, pchURL);
            }
            return true;
        }
    } else {
        return CPanel2D::OnMouseButtonUp(code);
    }

    return CPanel2D::OnMouseButtonUp(code);
}

} // namespace panorama
