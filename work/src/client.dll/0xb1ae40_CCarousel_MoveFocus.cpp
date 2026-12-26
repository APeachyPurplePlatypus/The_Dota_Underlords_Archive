// src: event names from the registrars of the event types below; event classes from RTTI (.?AV?$CUIEvent1@H@panorama@@).
// Area panorama: --toolset 14.29.30148 --profile valve, /Ob3 /fp:fast.
#define SOURCE2_NO_GLOBAL_NEW
#include "include/panorama_dispatch_event.h"

namespace panorama {

struct MoveLeft {
    static CPanoramaSymbol s_symEvent; // src: client.dll:0x104c260
    static CUIEventType s_EventType;   // src: client.dll:0x104c260
    static IUIEvent* MakeEvent(IUIPanelClient* pTarget, int32_t nRepeats) {
        return new CUIEvent1<int32_t>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, nRepeats);
    }
};

struct MoveRight {
    static CPanoramaSymbol s_symEvent; // src: client.dll:0x104c264
    static CUIEventType s_EventType;   // src: client.dll:0x104c264
    static IUIEvent* MakeEvent(IUIPanelClient* pTarget, int32_t nRepeats) {
        return new CUIEvent1<int32_t>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, nRepeats);
    }
};

// client.dll:0xb173f0
bool CCarousel::OnMouseScroll(const CPanelPtr<IUIPanel>& pPanel, int nRepeats) {
    IUIPanel* pRegionPanel = pPanel.Get();
    CPanel2D* pRegion = pRegionPanel ? static_cast<CPanel2D*>(pRegionPanel->ClientPtr()) : nullptr;
    if (pRegion == m_pLeftScrollRegion) {
        if (m_pFocusedChild.Get())
            DispatchEvent(MoveLeft(), m_pFocusedChild.Get(), nRepeats);
        return true;
    }
    if (pRegion == m_pRightScrollRegion) {
        if (m_pFocusedChild.Get())
            DispatchEvent(MoveRight(), m_pFocusedChild.Get(), nRepeats);
        return true;
    }
    return false;
}

const float k_flMinMoveInterval = 0.12f; // guess: name; a wrapping carousel moves at most once in this time

// client.dll:0xb1ae40
bool CCarousel::OnMoveLeft(int nRepeats) {
    if (GetChildCount() == 0)
        return false;

    if (m_bWrap && UIEngine()->GetCurrentFrameTime() - m_flLastMoveTime < k_flMinMoveInterval) {
        if (!m_bMoveQueued) {
            float flDelay = k_flMinMoveInterval - UIEngine()->GetCurrentFrameTime() - m_flLastMoveTime;
            DispatchEventAsync(flDelay, MoveLeft(), this, nRepeats);
            m_bMoveQueued = true;
        }
    } else {
        m_bMoveQueued = false;
        m_flLastMoveTime = UIEngine()->GetCurrentFrameTime();

        CPanel2D* pFocused = m_pFocusedChild.Get();
        int nIndex = pFocused ? m_pPanel->GetChildIndex(pFocused->UIPanel()) : -1;
        int nRemaining = m_bWrap ? GetChildCount() - 1 : nIndex;
        nIndex = (nIndex == 0) ? GetChildCount() - 1 : nIndex - 1;
        while (true) {
            if (nRemaining <= 0)
                return false;
            CPanel2D* pChild = GetChild(nIndex);
            if (pChild->m_pPanel->IsVisible() && pChild->m_pPanel->IsEnabled() && pChild->m_pPanel->SetFocus())
                break;
            nRemaining--;
            nIndex = (nIndex == 0) ? GetChildCount() - 1 : nIndex - 1;
        }
        SendFocusedChildChanged();
    }
    return true;
}

// client.dll:0xb1b110
bool CCarousel::OnMoveRight(int nRepeats) {
    if (GetChildCount() == 0)
        return false;

    if (m_bWrap && UIEngine()->GetCurrentFrameTime() - m_flLastMoveTime < k_flMinMoveInterval) {
        if (!m_bMoveQueued) {
            float flDelay = k_flMinMoveInterval - UIEngine()->GetCurrentFrameTime() - m_flLastMoveTime;
            DispatchEventAsync(flDelay, MoveRight(), this, nRepeats);
            m_bMoveQueued = true;
        }
    } else {
        m_bMoveQueued = false;
        m_flLastMoveTime = UIEngine()->GetCurrentFrameTime();

        CPanel2D* pFocused = m_pFocusedChild.Get();
        int nIndex = pFocused ? m_pPanel->GetChildIndex(pFocused->UIPanel()) : -1;
        int nOffset = m_bWrap ? -nIndex : 0;
        while (true) {
            if (nOffset + nIndex >= GetChildCount() - 1)
                return false;
            nIndex++;
            CPanel2D* pChild = GetChild(nIndex % GetChildCount());
            if (pChild->m_pPanel->IsVisible() && pChild->m_pPanel->IsEnabled() && pChild->m_pPanel->SetFocus())
                break;
        }
        SendFocusedChildChanged();
    }
    return true;
}

} // namespace panorama
