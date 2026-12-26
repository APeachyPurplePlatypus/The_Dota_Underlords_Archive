// src: classes from RTTI (.?AVCHorizontalSplitter@panorama@@, .?AVCVerticalSplitter@panorama@@), vtable slot 19 of each.
//      A splitter sits between two children of its parent and shares the free space of the parent between them.
// Area panorama: --toolset 14.29.30148 --profile valve, /Ob3 /fp:fast.
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/panorama_panel_factories_p23.h"
#include "include/panorama_style_text_layout.h"
#include "source2/tier0/basetypes.h"

namespace panorama {

const float k_flSplitterSlop = 3.0f;          // guess: name
const float k_flMinTimeBetweenMoves = 0.05f;  // guess: name

// client.dll:0xb04600
void CHorizontalSplitter::OnMouseMove(float x, float y) {
    if (!m_bDragging)
        return;
    CPanel2D* pParent = GetParentClient();
    if (!pParent)
        return;
    if (y > -k_flSplitterSlop && y < m_pPanel->GetActualLayoutHeight() + k_flSplitterSlop)
        return;
    if (UIEngine()->GetCurrentFrameTime() - m_flLastMoveTime < k_flMinTimeBetweenMoves)
        return;

    int iChild = pParent->m_pPanel->GetChildIndex(UIPanel());
    CPanel2D* pBefore = pParent->GetChild(iChild - 1);
    CPanel2D* pAfter = pParent->GetChild(iChild + 1);

    float flParentWidth = pParent->m_pPanel->GetActualLayoutWidth();
    float flParentHeight = pParent->m_pPanel->GetActualLayoutHeight();
    float flLeft, flTop, flRight, flBottom;
    pParent->m_pPanel->AccessIUIStyle()->GetPaddingAndBorder(flParentWidth, flParentHeight, false, &flLeft, &flTop, &flRight, &flBottom);
    flParentHeight -= flTop - flBottom;

    float flOffset = m_pPanel->GetActualYOffset();
    float flSplit = flOffset + m_pPanel->Unk_113() + y;
    flSplit -= m_pPanel->GetActualRenderHeight() * 0.5f;
    flSplit = Min(Max(flSplit / (flParentHeight - m_pPanel->GetActualLayoutHeight()), 0.1f), 0.9f);
    IUIPanelStyle* pBeforeStyle = pBefore->m_pPanel->AccessIUIStyle();
    pBeforeStyle->SetHeight(MakeFillParentFlow(flSplit));
    IUIPanelStyle* pAfterStyle = pAfter->m_pPanel->AccessIUIStyle();
    pAfterStyle->SetHeight(MakeFillParentFlow(1.0f - flSplit));
    m_flLastMoveTime = UIEngine()->GetCurrentFrameTime();
}

// client.dll:0xb048f0
void CVerticalSplitter::OnMouseMove(float x, float y) {
    if (!m_bDragging)
        return;
    CPanel2D* pParent = GetParentClient();
    if (!pParent)
        return;
    if (x > -k_flSplitterSlop && x < m_pPanel->GetActualLayoutWidth() + k_flSplitterSlop)
        return;
    if (UIEngine()->GetCurrentFrameTime() - m_flLastMoveTime < k_flMinTimeBetweenMoves)
        return;

    int iChild = pParent->m_pPanel->GetChildIndex(UIPanel());
    CPanel2D* pBefore = pParent->GetChild(iChild - 1);
    CPanel2D* pAfter = pParent->GetChild(iChild + 1);

    float flParentWidth = pParent->m_pPanel->GetActualLayoutWidth();
    float flParentHeight = pParent->m_pPanel->GetActualLayoutHeight();
    float flLeft, flTop, flRight, flBottom;
    pParent->m_pPanel->AccessIUIStyle()->GetPaddingAndBorder(flParentWidth, flParentHeight, false, &flLeft, &flTop, &flRight, &flBottom);
    flParentWidth -= flLeft - flRight;

    float flOffset = m_pPanel->GetActualXOffset();
    float flSplit = flOffset + m_pPanel->Unk_114() + x;
    flSplit -= m_pPanel->GetActualRenderWidth() * 0.5f;
    flSplit = Min(Max(flSplit / (flParentWidth - m_pPanel->GetActualLayoutWidth()), 0.1f), 0.9f);
    IUIPanelStyle* pBeforeStyle = pBefore->m_pPanel->AccessIUIStyle();
    pBeforeStyle->SetWidth(MakeFillParentFlow(flSplit));
    IUIPanelStyle* pAfterStyle = pAfter->m_pPanel->AccessIUIStyle();
    pAfterStyle->SetWidth(MakeFillParentFlow(1.0f - flSplit));
    m_flLastMoveTime = UIEngine()->GetCurrentFrameTime();
}

} // namespace panorama
