// src: client.dll: CPanel2D::InitPanel (0xafa260) registers the handlers for the events named in panorama/panel2d.h; the name strings
//      are in the event table (dynamic initializers 0x066820..0x069330).
// Recipe: panorama area, 14.29.30148 valve /Ob3 /fp:fast.
#include <float.h>
#include "source2/panorama/panel2d.h"
#include "source2/panorama/iuipanelstyle.h"
#include "source2/panorama/scroll_bar.h"

namespace panorama {

// client.dll:0xaf6110
bool CPanel2D::AreChildrenClonable()
{
    for (int i = 0; i < GetChildCount(); i++) {
        if (!GetChild(i)->IsClonable())
            return false;
    }
    return true;
}

// client.dll:0xaf63a0
void CPanel2D::ClearStyleProperty(const CStyleSymbol& symProperty)
{
    if (m_pPanel->AccessIUIStyle()->BHasOwnProperty(symProperty)) {
        m_pPanel->AccessIUIStyle()->ClearProperty(symProperty);
        m_pPanel->MarkStylesDirty(false);
    }
}

// client.dll:0xaf6f00
bool CPanel2D::EventDragScrollEnd(const CPanelPtr<IUIPanel>& pPanel, int nX, int nY, float flVelocityX, float flVelocityY)
{
    if (UIPanel()->GetHorizontalScrollBar())
        UIPanel()->GetHorizontalScrollBar()->OnDragScrollEnd(nX, flVelocityX);
    if (UIPanel()->GetVerticalScrollBar())
        UIPanel()->GetVerticalScrollBar()->OnDragScrollEnd(nY, flVelocityY);
    return true;
}

// client.dll:0xaf6fb0
bool CPanel2D::EventDragScrollMouseMove(const CPanelPtr<IUIPanel>& pPanel, int nX, int nY, int nStartX, int nStartY)
{
    if (UIPanel()->GetHorizontalScrollBar())
        UIPanel()->GetHorizontalScrollBar()->OnDragScroll(nX, nStartX);
    if (UIPanel()->GetVerticalScrollBar())
        UIPanel()->GetVerticalScrollBar()->OnDragScroll(nY, nStartY);
    return true;
}

// client.dll:0xaf7060
bool CPanel2D::EventDragScrollStart(const CPanelPtr<IUIPanel>& pPanel)
{
    if (UIPanel()->GetHorizontalScrollBar())
        UIPanel()->GetHorizontalScrollBar()->OnDragScrollStart();
    if (UIPanel()->GetVerticalScrollBar())
        UIPanel()->GetVerticalScrollBar()->OnDragScrollStart();
    return true;
}

// client.dll:0xaf79d0
bool CPanel2D::EventPageDown()
{
    IUIScrollBar* pScrollBar = UIPanel()->GetVerticalScrollBar();
    if (!pScrollBar)
        return false;
    float flWindowSize = pScrollBar->GetWindowSize();
    pScrollBar->SetScrollPosition(pScrollBar->GetScrollPos() + flWindowSize, false);
    return true;
}

// client.dll:0xaf7ab0
bool CPanel2D::EventPageRight()
{
    IUIScrollBar* pScrollBar = UIPanel()->GetHorizontalScrollBar();
    if (!pScrollBar)
        return false;
    float flWindowSize = pScrollBar->GetWindowSize();
    pScrollBar->SetScrollPosition(pScrollBar->GetScrollPos() + flWindowSize, false);
    return true;
}

// client.dll:0xaf85c0
bool CPanel2D::EventScrollDown()
{
    IUIScrollBar* pScrollBar = UIPanel()->GetVerticalScrollBar();
    if (!pScrollBar)
        return false;
    pScrollBar->SetScrollPosition(pScrollBar->GetScrollPos() + 32.0f, false);
    return true;
}

// client.dll:0xaf8620
bool CPanel2D::EventScrollLeft()
{
    IUIScrollBar* pScrollBar = UIPanel()->GetHorizontalScrollBar();
    if (!pScrollBar)
        return false;
    pScrollBar->SetScrollPosition(pScrollBar->GetScrollPos() - 48.0f, false);
    return true;
}

// client.dll:0xaf86a0
bool CPanel2D::EventScrollRight()
{
    IUIScrollBar* pScrollBar = UIPanel()->GetHorizontalScrollBar();
    if (!pScrollBar)
        return false;
    pScrollBar->SetScrollPosition(pScrollBar->GetScrollPos() + 48.0f, false);
    return true;
}

// client.dll:0xaf8700
bool CPanel2D::EventScrollUp()
{
    IUIScrollBar* pScrollBar = UIPanel()->GetVerticalScrollBar();
    if (!pScrollBar)
        return false;
    pScrollBar->SetScrollPosition(pScrollBar->GetScrollPos() - 32.0f, false);
    return true;
}

// client.dll:0xaf8760
bool CPanel2D::EventScrollToBottom(const CPanelPtr<IUIPanel>& pPanel)
{
    if (UIPanel()->GetVerticalScrollBar()) {
        m_pPanel->ScrollToBottom();
        return true;
    }
    return false;
}

// client.dll:0xaf87a0
bool CPanel2D::EventScrollToTop(const CPanelPtr<IUIPanel>& pPanel)
{
    if (UIPanel()->GetVerticalScrollBar()) {
        m_pPanel->ScrollToTop();
        return true;
    }
    return false;
}

// client.dll:0xaf87e0
bool CPanel2D::EventSetPanelEnabled(const CPanelPtr<IUIPanel>& pPanel, bool bEnabled)
{
    m_pPanel->SetEnabled(bEnabled);
    return true;
}

// client.dll:0xaf9cb0
void CPanel2D::GetPosition(CUILength* pX, CUILength* pY, CUILength* pZ, bool bIncludeUIScaleFactor)
{
    m_pPanel->AccessIUIStyle()->GetPosition(pX, pY, pZ, bIncludeUIScaleFactor);
}

// client.dll:0xaf9dc0
CUILength CPanel2D::GetStyleHeight()
{
    CUILength length = {FLT_MIN, 0};
    m_pPanel->AccessIUIStyle()->GetHeight(&length);
    return length;
}

// client.dll:0xaf9e00
CUILength CPanel2D::GetStyleWidth()
{
    CUILength length = {FLT_MIN, 0};
    m_pPanel->AccessIUIStyle()->GetWidth(&length);
    return length;
}

// client.dll:0xafdf40
void CPanel2D::SetHorizontalScrollPosition(float flPos, bool bImmediate)
{
    if (IUIScrollBar* pScrollBar = UIPanel()->GetHorizontalScrollBar())
        pScrollBar->SetScrollPosition(flPos, bImmediate);
}

// client.dll:0xafe2c0
void CPanel2D::SetVerticalScrollPosition(float flPos, bool bImmediate)
{
    if (IUIScrollBar* pScrollBar = UIPanel()->GetVerticalScrollBar())
        pScrollBar->SetScrollPosition(flPos, bImmediate);
}

// client.dll:0xafef40
void CPanel2D::SetOpacity(float flOpacity)
{
    m_pPanel->AccessIUIStyleDirty()->SetOpacity(flOpacity);
}

// client.dll:0xafef80
void CPanel2D::SetPosition(CUILength x, CUILength y, CUILength z, bool bImmediate)
{
    m_pPanel->AccessIUIStyleDirty()->SetPosition(x, y, z, bImmediate);
}

// client.dll:0xafefd0
void CPanel2D::SetPositionWithoutTransition(CUILength x, CUILength y, CUILength z, bool bImmediate)
{
    m_pPanel->AccessIUIStyleDirty()->SetPositionWithoutTransition(x, y, z, bImmediate);
}

} // namespace panorama
