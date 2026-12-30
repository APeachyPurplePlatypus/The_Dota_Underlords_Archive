#include "include/cdac_ui_hud_tutorial.h"
#include "source2/dac_client_simulation.h"
#include "source2/dac_definitions.h"
#include "source2/panorama_event.h"
#include "source2/tier1/fmtstr.h"
#define SOURCE2_ENTITY_MATH_TYPES_DEFINED // Vector and QAngle come from dac_client_simulation.h
#include "source2/tier1/kv3.h"

CUIEventType g_DACTutorialFireTrigger; // src: str - "DACTutorialFireTrigger" registered at client.dll:0x0113b0

static inline panorama::IUIEvent* MakeTutorialTrigger(const char* trigger) {
    using TutorialTrigger = panorama::CUIEvent2<const char*, const char*>;
    return new TutorialTrigger(g_DACTutorialFireTrigger, nullptr, trigger, "");
}

// src: client.dll:0x167690, called by OnHudUpdate
void CDAC_UI_Hud_Tutorial::UpdateDebugText() {
    if (m_pNextState == m_pCurrentState)
        return;

    constexpr unsigned int outroEventsKey = 0x2955d9df;
    constexpr unsigned int introEventsKey = 0xac9dc87f;
    constexpr int debugLabelTextType = 2;

    m_vecDelayedEvents.RemoveAll();
    if (m_pCurrentState)
        QueuePanoramaEvents(m_pCurrentState->m_pKVData->FindMemberStatic(outroEventsKey, "outroPanoramaEvents"));

    m_pCurrentState = m_pNextState;
    m_pDebugTutorialText->SetText("", debugLabelTextType);
    if (m_pCurrentState) {
        m_pDebugTutorialText->SetText(CFmtStr("State name: %s", m_pCurrentState->m_pszName), debugLabelTextType);
        QueuePanoramaEvents(m_pCurrentState->m_pKVData->FindMemberStatic(introEventsKey, "introPanoramaEvents"));
    }
    SendDelayedEvents();

    auto* engine = g_pUIEngine;
    engine->DispatchEvent(MakeTutorialTrigger("Always"));
    engine = g_pUIEngine;
    engine->DispatchEvent(MakeTutorialTrigger(g_DACClientSimulation.m_bIsSingleHumanGame
        ? "IsSingleHumanGame" : "IsMultipleHumanGame"));
}
