// src: str "-----------------\n removed reward lock '%s'\n", " * [lock] '%s'\n"
#include "source2/client_reward_popup_queue.h"
#include "source2/tier1/convar.h"

extern "C" __declspec(dllimport) int LoggingSystem_Log(int channelID, LoggingSeverity_t severity, const char* pMessageFormat, ...);

extern ConVar dac_print_reward_locks; // src: client.dll:0x115ed00

// client.dll:0x6c5ac0
void CDACRewardPopupQueue::RemoveLock(CUtlString sLock) {
    RemoveLockSilently(sLock);
    if (dac_print_reward_locks.GetInt()) {
        if (LoggingSystem_IsChannelEnabled(LOG_GENERAL, LS_WARNING))
            LoggingSystem_Log(LOG_GENERAL, LS_WARNING, "-----------------\n removed reward lock '%s'\n\n", sLock.Get());
        for (int i = m_Locks.FirstHandle(); i != -1; i = m_Locks.NextHandle(i)) {
            if (LoggingSystem_IsChannelEnabled(LOG_GENERAL, LS_WARNING))
                LoggingSystem_Log(LOG_GENERAL, LS_WARNING, " * [lock] '%s'\n", m_Locks.m_table[i].m_KV.m_Key.Get());
        }
    }
    if (m_Locks.m_nCount <= 0)
        ShowNextPopup();
}
