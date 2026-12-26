// src: RTTI .?AVCDAC_UI_Hud_Tutorial@@ (handler stored by client.dll:0x165c5d); str "transitionEvents", "trigger", "triggerArg",
//      "transitionToState"
#include "include/cdac_ui_hud_tutorial.h"
#include "source2/client_dac_input.h"
#include "source2/dac_client_simulation.h"
#include "source2/dac_definitions.h"
#include "source2/dac_game_manager.h"
#define SOURCE2_ENTITY_MATH_TYPES_DEFINED // Vector / QAngle come from dac_client_simulation.h
#include "source2/tier1/kv3.h"

// guess: name. src: client.dll:0x167ac0 (true in the tutorial game mode 7; in game mode 2 it asks a map)
bool IsTutorialHudEnabled();

// guess: name. The game mode in which the server keeps the tutorial state.
const int k_nGameModeTutorial = 7;

// client.dll:0x1668e0
bool CDAC_UI_Hud_Tutorial::OnTutorialTrigger(const char* pszTrigger, const char* pszTriggerArg) {
    if (!IsTutorialHudEnabled() || !m_pCurrentState)
        return true;

    KeyValues3* pTransitionEvents = m_pCurrentState->m_pKVData->FindMemberStatic(0xb627ac32, "transitionEvents");
    for (int i = 0; pTransitionEvents && i < pTransitionEvents->GetArrayElementCount(); ++i) {
        const KeyValues3* pEvent = pTransitionEvents->GetArrayElementChecked(i);
        const char* pszEventTrigger = pEvent->GetMemberStringRaw(CKV3MemberName(0x41bc2b3d, "trigger"), "");
        const char* pszEventTriggerArg = pEvent->GetMemberStringRaw(CKV3MemberName(0xe139bbdc, "triggerArg"), "");
        const char* pszNextState = pEvent->GetMemberStringRaw(CKV3MemberName(0xb7fdd336, "transitionToState"), "");

        if (V_stricmp_fast(pszEventTrigger, pszTrigger) != 0)
            continue;
        if (pszEventTriggerArg && pszEventTriggerArg[0] && V_stricmp_fast(pszEventTriggerArg, pszTriggerArg) != 0)
            continue;

        const DACTutorialDef_State* pNextState = g_pDACGameManager->FindTutorialStateByName(pszNextState);
        if (pNextState) {
            if (g_DACClientSimulation.m_nGameMode == k_nGameModeTutorial)
                g_DACInput.RequestTutorialState(pNextState);
            else
                m_pNextState = pNextState;
        }
        break;
    }
    return true;
}
