// game/server/hltvdirector.cpp
// src: public Source SDK 2013 CHLTVDirector (InitRandomOrder, FindFirstEvent, RemoveEventsFromHistory, Shutdown)
#include "../../include/source2/server_hltvdirector.h"
#include "../../include/source2/gameeventmanager.h"

extern "C" __declspec(dllimport) int RandomInt(int iMinVal, int iMaxVal); // src: imp:RandomInt

extern int LOG_HLTV;                 // src: server.dll:0x127ebec guess: name
extern ConVar tv_log_director_events; // src: server.dll:0x12859d0

#define MAX_PLAYERS 256 // public SDK name; server.dll:0x86a106

static int s_RndOrder[MAX_PLAYERS]; // server.dll:0x12982c0

// server.dll:0x86a100. The result is the number of entries in use.
void InitRandomOrder(int nFields) {
    if (nFields > MAX_PLAYERS)
        nFields = MAX_PLAYERS;

    for (int i = 0; i < nFields; i++) {
        s_RndOrder[i] = i;
    }

    for (int i = 0; i < (nFields / 2); i++) {
        int pos1 = RandomInt(0, nFields - 1);
        int pos2 = RandomInt(0, nFields - 1);
        int temp = s_RndOrder[pos1];
        s_RndOrder[pos1] = s_RndOrder[pos2];
        s_RndOrder[pos2] = temp;
    }
}

void CHLTVDirector::RemoveEventsFromHistory(int tick) {
    int nOldCount = m_EventHistory.Count();
    int index = m_EventHistory.FirstInorder();

    while (index != m_EventHistory.InvalidIndex()) {
        CHLTVGameEvent& dc = m_EventHistory[index];

        if ((dc.m_Tick < tick) || (tick == -1)) {
            g_pGameEventManager->FreeEvent(dc.m_Event);
            dc.m_Event = nullptr;
            m_EventHistory.RemoveAt(index);
            index = m_EventHistory.FirstInorder(); // start again
        } else {
            index = m_EventHistory.NextInorder(index);
        }
    }

    if (tv_log_director_events.GetInt() && nOldCount != m_EventHistory.Count()) {
        if (LoggingSystem_IsChannelEnabled(LOG_HLTV, LS_WARNING))
            LoggingSystem_Log(LOG_HLTV, LS_WARNING, "CHLTVDirector: Removed %d events at tick %d\n", nOldCount - m_EventHistory.Count(), tick);
    }
}

// server.dll:0x86a310
void CHLTVDirector::Shutdown() {
    delete m_pOwned;
    m_pOwned = nullptr;

    RemoveEventsFromHistory(-1); // all
    m_nNextEventSequence = 0;
}
