// src: guess - QueuePopup, from "popup queued" and the reward lock diagnostics.
#include "source2/client_reward_popup_queue.h"
#include "source2/panorama/panel2d.h"
#include "source2/tier1/convar.h"

extern "C" __declspec(dllimport) int LoggingSystem_Log(int channelID, LoggingSeverity_t severity, const char* pMessageFormat, ...);
extern ConVar dac_print_reward_locks; // src: client.dll:0x115ed00

static CDACRewardPopupQueue::PopupPtr_t PopupHandle(panorama::CPanel2D* pPopup) {
    CDACRewardPopupQueue::PopupPtr_t handle;
    panorama::IUIPanel* panel = pPopup ? pPopup->UIPanel() : nullptr;
    if (panel)
        handle.m_Handle = g_pUIEngine->GetPanelHandle(panel);
    else
        handle.m_Handle = g_InvalidPanelHandle;
    return handle;
}

void CDACRewardPopupQueue::QueuePopup(panorama::CPanel2D* pPopup, int nWhere) {
    enum { kNormal = 0, kLate = 1 };
    if (nWhere == kNormal)
        m_vecPopups.AddToTail(PopupHandle(pPopup));
    if (nWhere == kLate)
        m_vecLatePopups.AddToTail(PopupHandle(pPopup));

    if (m_Locks.m_nCount <= 0) {
        ShowNextPopup();
        return;
    }
    if (!dac_print_reward_locks.GetInt())
        return;

    if (LoggingSystem_IsChannelEnabled(LOG_GENERAL, LS_WARNING))
        LoggingSystem_Log(LOG_GENERAL, LS_WARNING, "-----------------\n popup queued \n\n");
    for (int i = m_Locks.FirstHandle(); i != -1; i = m_Locks.NextHandle(i)) {
        if (LoggingSystem_IsChannelEnabled(LOG_GENERAL, LS_WARNING))
            LoggingSystem_Log(LOG_GENERAL, LS_WARNING, " * [lock] '%s'\n", m_Locks.m_table[i].m_KV.m_Key.Get());
    }
}
