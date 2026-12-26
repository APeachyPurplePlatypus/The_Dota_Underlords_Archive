// src: RTTI .?AVCDAC_UI_RoundStart@@ (handlers registered by the constructor client.dll:0x1eb2a0); str "FadeNextRound"
#define PANORAMA_GAME_INLINE_NEW
#include "source2/client_dac_input.h"
#include "source2/client_panorama_puzzle_round_event_parsers.h"
#include "source2/client_ui_round_start.h"
#include "source2/panorama_event.h"

// guess: class shapes (event descriptors with the type id and MakeEvent); names from the registered event strings.
class DACStartTickupSequence {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10a9370
    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, int nTickup, float flDelay) {
        return new panorama::CUIEvent2<int, float>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, nTickup, flDelay);
    }
};

class DACRoundStartKill {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10a936c
    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget) {
        return new panorama::CUIEvent0(s_EventType, pTarget ? pTarget->UIPanel() : nullptr);
    }
};

// client.dll:0x1ebea0. Each step comes faster than the one before.
bool CDAC_UI_RoundStart::OnStartTickupSequence(int nTickup, float flDelay) {
    if (nTickup >= m_vecTickups.Count() || nTickup < 0)
        return true;

    const RoundStartTickup_t& tickup = m_vecTickups[nTickup];
    m_pPanel->GetAttribute(tickup.m_pszVariable, tickup.m_nStart);
    const size_t nValue = tickup.m_nEnd;
    SetDialogVariableInt(tickup.m_pszVariable, nValue);
    m_pPanel->SetAttribute(tickup.m_pszVariable, static_cast<int>(nValue));
    if (tickup.m_pszLabelVariable && tickup.m_pszLabel)
        SetDialogVariableLocString(tickup.m_pszLabelVariable, tickup.m_pszLabel);

    if (nValue < static_cast<size_t>(tickup.m_nEnd)) {
        flDelay *= 0.9f;
        panorama::UIEngine()->DispatchEventAsync(flDelay, DACStartTickupSequence::MakeEvent(nullptr, nTickup, flDelay));
    }
    return true;
}

// client.dll:0x1eca40
bool CDAC_UI_RoundStart::OnRoundStartDismiss() {
    if (!m_bDevRoundStart)
        OnRoundStartEnd();
    return true;
}

// client.dll:0x1eca60
bool CDAC_UI_RoundStart::OnClosePopOvers() {
    if (!m_bShowing)
        return true;
    return OnRoundStartEnd();
}

// client.dll:0x1eca70
bool CDAC_UI_RoundStart::OnRoundStartEnd() {
    enum { OVERLAY_ROUND_START = 2 };

    m_bShowing = false;
    for (int i = 0; i < m_vecTickups.Count(); ++i)
        m_pPanel->RemoveClass(m_vecTickups[i].m_pszShowClass);
    m_vecTickups.RemoveAll();
    m_nNextTickup = 0;

    if (m_pRoundStartAnim) {
        m_pRoundStartAnim->RemovePaintin();
        panorama::UIEngine()->DispatchEventAsync(m_pRoundStartAnim->m_nFrameCount * m_pRoundStartAnim->m_flFrameRate,
                                                 DACRoundStartKill::MakeEvent(nullptr));
    } else {
        m_pPanel->RemoveClass("Visible");
    }
    m_pPanel->RemoveClass("FadeNextRound");
    m_pPanel->ApplyStyles(true);
    g_DACInput.m_vecOverlays.FindAndRemove(OVERLAY_ROUND_START);
    return true;
}

// client.dll:0x1ecc40
bool CDAC_UI_RoundStart::OnAddNextGoldPanel() {
    if (m_vecTickups.Count() <= 0 || m_nNextTickup >= m_vecTickups.Count())
        return true;

    const int nTickup = m_nNextTickup;
    const RoundStartTickup_t& tickup = m_vecTickups[nTickup];
    const int nValue = tickup.m_nStart;
    SetDialogVariableInt(tickup.m_pszVariable, nValue);
    m_pPanel->SetAttribute(tickup.m_pszVariable, nValue);
    if (tickup.m_pszLabelVariable && tickup.m_pszLabel)
        SetDialogVariableLocString(tickup.m_pszLabelVariable, tickup.m_pszLabel);
    m_pPanel->AddClass(tickup.m_pszShowClass);
    panorama::UIEngine()->DispatchEventAsync(0.05f, DACStartTickupSequence::MakeEvent(nullptr, nTickup, 0.125f));
    ++m_nNextTickup;

    panorama::UIEngine()->DispatchEventAsync(GetTickupInterval(), CreateUIEvent_DACAddNextGoldPanel(this));
    return true;
}
