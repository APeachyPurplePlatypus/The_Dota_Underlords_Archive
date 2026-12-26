// game/server/hltvdirector.cpp
// src: public Source SDK 2013 CHLTVDirector (FireGameEvent, StartNewShot, the shot starters and FindBestGameEvent);
//      RTTI .?AVCHLTVDirector@@ (vtable server.dll:0xf45898).
// StartInstantBroadcastShot matches only as a /GL link (0x86c7a0_CHLTVDirector_StartInstantBroadcastShot.group.json), which expands
// RemoveEventsFromHistory there and keeps the separate copy; the others match in the object and in the link.
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/server_hltvdirector.h"
#include "source2/gameeventmanager.h"
#include "source2/server_engine_entity_ops.h"

#include <string.h>

extern "C" __declspec(dllimport) float RandomFloat(float flMinVal = 0.0f, float flMaxVal = 1.0f); // src: imp:vstdlib.dll!RandomFloat

extern int LOG_HLTV;                  // src: server.dll:0x127ebec guess: name
extern ConVar tv_log_director_events; // src: server.dll:0x12859d0

#define TIME_TO_TICKS(dt) ((int)(0.5f + (float)(dt) / gpGlobals->m_flTickInterval))
#define TICKS_TO_TIME(t) (gpGlobals->m_flTickInterval * (t))
#define MAX_PLAYERS 33 // the size of the ranking table in server.dll:0x86b320, as m_pActivePlayers

#define MIN(a, b) (((a) < (b)) ? (a) : (b))
#define MAX(a, b) (((a) > (b)) ? (a) : (b))

inline CEntityIndex EntIndex(CBaseEntity* pEntity) {
    CEntityIndex nIndex = pEntity->GetEntityIndex();
    return nIndex;
}

// src: public SDK tier1/utlrbtree.h Insert with FindInsertionPosition: an equal key goes to the right.
template <class T, class I, typename L, class M>
I CUtlRBTree<T, I, L, M>::InsertAllowDuplicates(const T& insert) {
    I parent = InvalidIndex();
    bool leftchild = false;

    I current = m_Root;
    while (current != InvalidIndex()) {
        parent = current;
        if (m_LessFunc(insert, Element(current))) {
            leftchild = true;
            current = LeftChild(current);
        } else {
            leftchild = false;
            current = RightChild(current);
        }
    }

    I newNode = NewNode(&insert);
    LinkToParent(newNode, parent, leftchild);
    InsertRebalance(newNode);
    ++m_NumElements;
    return newNode;
}

// server.dll:0x86bdb0 (502 B)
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

// server.dll:0x86a480 (474 B)
void CHLTVDirector::FireGameEvent(IGameEvent* event) {
    if (!m_pHLTVServer)
        return; // don't do anything

    CHLTVGameEvent gameevent;

    gameevent.m_Event = g_pGameEventManager->DuplicateEvent(event);
    gameevent.m_Priority = event->GetInt("priority", -1); // priorities are leveled between 0..10, -1 means ignore
    gameevent.m_Tick = gpGlobals->m_nTickCount;
    gameevent.m_nSequence = m_nNextEventSequence++;

    m_EventHistory.InsertAllowDuplicates(gameevent);

    if (tv_log_director_events.GetInt()) {
        if (LoggingSystem_IsChannelEnabled(LOG_HLTV, LS_WARNING))
            LoggingSystem_Log(LOG_HLTV, LS_WARNING, "HLTVDirector: Inserted game event %s at tick %d (%d total)\n", event->GetName(), gpGlobals->m_nTickCount, m_EventHistory.Count());
    }

    OnEventInserted(gameevent);
}

// server.dll:0x86b850 (575 B)
void CHLTVDirector::StartBestFixedCameraShot(bool bForce) {
    float flCameraRanking[MAX_NUM_CAMERAS];

    if (m_nNumFixedCameras <= 0)
        return;

    memset(flCameraRanking, 0, sizeof(flCameraRanking));

    int firstIndex = FindFirstEvent(m_nBroadcastTick);

    int index = firstIndex;

    float flBestRank = -1.0f;
    int iBestCamera = -1;
    int iBestTarget = -1;

    while (index != m_EventHistory.InvalidIndex()) {
        CHLTVGameEvent& dc = m_EventHistory[index];

        if (dc.m_Tick >= m_nNextShotTick)
            break; // search for next 3 seconds

        if (strcmp(dc.m_Event->GetName(), "hltv_rank_camera") == 0) {
            int index = dc.m_Event->GetInt("index");
            flCameraRanking[index] += dc.m_Event->GetFloat("rank");

            // find best camera
            if (flCameraRanking[index] > flBestRank) {
                iBestCamera = index;
                flBestRank = flCameraRanking[index];
                iBestTarget = dc.m_Event->GetInt("target");
            }
        }

        index = m_EventHistory.NextInorder(index);
    }

    if (!bForce && flBestRank == 0) {
        // if we are not forcing a fixed camera shot, switch to player chase came
        // if no camera shows any players
        StartBestPlayerCameraShot();
    } else if (iBestCamera != -1) {
        // view over all shot
        StartFixedCameraShot(iBestCamera, iBestTarget);
    }
}

// server.dll:0x86b320 (623 B)
void CHLTVDirector::StartBestPlayerCameraShot() {
    float flPlayerRanking[MAX_PLAYERS];

    memset(flPlayerRanking, 0, sizeof(flPlayerRanking));

    int firstIndex = FindFirstEvent(m_nBroadcastTick);

    int index = firstIndex;

    float flBestRank = -1.0f;
    int iBestCamera = -1;
    int iBestTarget = -1;

    while (index != m_EventHistory.InvalidIndex()) {
        CHLTVGameEvent& dc = m_EventHistory[index];

        if (dc.m_Tick >= m_nNextShotTick)
            break; // search for next 3 seconds

        if (strcmp(dc.m_Event->GetName(), "hltv_rank_entity") == 0) {
            int index = dc.m_Event->GetInt("index");

            if (index < MAX_PLAYERS) {
                flPlayerRanking[index] += dc.m_Event->GetFloat("rank");

                // find best camera
                if (flPlayerRanking[index] > flBestRank) {
                    iBestCamera = index;
                    flBestRank = flPlayerRanking[index];
                    iBestTarget = dc.m_Event->GetInt("target");
                }
            }
        }

        index = m_EventHistory.NextInorder(index);
    }

    if (iBestCamera != -1) {
        // view over shoulder, randomly left or right
        StartChaseCameraShot(iBestCamera, iBestTarget, 112, 20, (RandomFloat() > 0.5f) ? 20 : -20, false);
    } else {
        StartBestFixedCameraShot(true);
    }
}

// server.dll:0x86bfb0 (286 B)
int CHLTVDirector::FindFirstEvent(int tick) {
    int index = m_EventHistory.FirstInorder();

    if (index == m_EventHistory.InvalidIndex())
        return index; // no commands in list

    CHLTVGameEvent* event = &m_EventHistory[index];

    while (event->m_Tick < tick) {
        index = m_EventHistory.NextInorder(index);

        if (index == m_EventHistory.InvalidIndex())
            break;

        event = &m_EventHistory[index];
    }

    return index;
}

// server.dll:0x86cc80 (522 B)
CHLTVGameEvent* CHLTVDirector::FindBestGameEvent() {
    int bestEvent[4];
    int bestEventPrio[4];

    memset(bestEvent, 0, sizeof(bestEvent));
    memset(bestEventPrio, 0, sizeof(bestEventPrio));

    int index = FindFirstEvent(m_nBroadcastTick);

    // search for next 4*2 seconds
    for (int i = 0; i < 4; i++) {
        bestEventPrio[i] = 0;
        bestEvent[i] = 0;

        int tillTick = m_nBroadcastTick + TIME_TO_TICKS(2.0f * (1.0f + i));

        if (tillTick > m_nNextShotTick)
            break;

        // sum all action for the next time
        while (index != m_EventHistory.InvalidIndex()) {
            CHLTVGameEvent& event = m_EventHistory[index];

            if (event.m_Tick > tillTick)
                break;

            int priority = event.m_Priority;

            if (priority > bestEventPrio[i]) {
                bestEvent[i] = index;
                bestEventPrio[i] = priority;
            }

            index = m_EventHistory.NextInorder(index);
        }
    }

    if (!(bestEventPrio[0] || bestEventPrio[1] || bestEventPrio[2]))
        return nullptr; // no event found at all, give generic algorithm a chance

    // camera cut rules :

    if (bestEventPrio[1] >= bestEventPrio[0] && bestEventPrio[1] >= bestEventPrio[2] && bestEventPrio[1] >= bestEventPrio[3]) {
        return &m_EventHistory[bestEvent[1]];
    } else if (bestEventPrio[0] > bestEventPrio[1] && bestEventPrio[0] > bestEventPrio[2]) {
        return &m_EventHistory[bestEvent[0]];
    } else if (bestEventPrio[2] > bestEventPrio[3]) {
        return &m_EventHistory[bestEvent[2]];
    } else {
        if (bestEvent[0] == 0)
            return nullptr;

        return &m_EventHistory[bestEvent[0]];
    }
}

// server.dll:0x86bb20 (644 B)
void CHLTVDirector::CreateShotFromEvent(CHLTVGameEvent* event) {
    // show event at least for 2 more seconds after it occured
    const char* name = event->m_Event->GetName();

    bool bPlayerHurt = strcmp("player_hurt", name) == 0;
    bool bPlayerKilled = strcmp("player_death", name) == 0;
    bool bRoundStart = strcmp("round_start", name) == 0;
    bool bRoundEnd = strcmp("round_end", name) == 0;

    if (bPlayerHurt || bPlayerKilled) {
        CBasePlayer* victim = Server_PlayerByUserId(event->m_Event->GetInt("userid"));
        CBasePlayer* attacker = Server_PlayerByUserId(event->m_Event->GetInt("attacker"));

        if (!victim)
            return;

        if (attacker == victim || attacker == nullptr) {
            // player killed self or by WORLD
            StartChaseCameraShot(EntIndex(victim), 0, 96, 20, 0, false);
        } else // attacker != NULL
        {
            // check if we would show it from ineye view
            bool bInEye = (bPlayerKilled && RandomFloat(0, 1) > 0.33) || (bPlayerHurt && RandomFloat(0, 1) > 0.66);

            // if we show ineye view, show it more likely from killer
            if (RandomFloat(0, 1) > (bInEye ? 0.3f : 0.7f)) {
                V_swap(attacker, victim);
            }

            // hurting a victim is shown as chase more often
            // view from behind over head
            // lower view point, dramatic
            // view over shoulder, randomly left or right
            StartChaseCameraShot(EntIndex(victim), EntIndex(attacker), 96, -20, (RandomFloat() > 0.5f) ? 30 : -30, bInEye);
        }

        // shot 2 seconds after death/hurt
        m_nNextShotTick = MIN(m_nNextShotTick, (event->m_Tick + TIME_TO_TICKS(2.0)));
    } else if (bRoundStart || bRoundEnd) {
        StartBestFixedCameraShot(false);
    } else {
        DevMsg("No known TV shot for event %s\n", name);
    }
}

// server.dll:0x86c620 (383 B)
bool CHLTVDirector::StartCameraManShot() {
    int index = FindFirstEvent(m_nNextShotTick);

    // check for cameraman mode
    while (index != m_EventHistory.InvalidIndex()) {
        CHLTVGameEvent& dc = m_EventHistory[index];

        // only check if this is the current tick
        if (dc.m_Tick > m_nBroadcastTick)
            break;

        if (strcmp(dc.m_Event->GetName(), "hltv_cameraman") == 0) {
            if (dc.m_Event->GetInt("index") > 0) {
                // ok, this guy is now the active camera man
                m_iCameraMan = dc.m_Event->GetInt("index");

                m_iPVSEntity = m_iCameraMan;
                m_nNextShotTick = m_nBroadcastTick + 1; // check setting right on next frame

                // send camera man command to client
                BroadcastEvent(dc.m_Event);

                return true;
            }
        }

        index = m_EventHistory.NextInorder(index);
    }

    return false; // no camera man found
}

// server.dll:0x86c7a0 (560 B)
void CHLTVDirector::StartInstantBroadcastShot() {
    m_nNextShotTick = m_nBroadcastTick + TIME_TO_TICKS(MAX_SHOT_LENGTH);

    if (m_iCameraManIndex > 0) {
        // camera man is still recording and live, resend camera man message
        IGameEvent* msg = g_pGameEventManager->CreateEvent("hltv_cameraman", true);
        if (msg) {
            msg->SetInt("index", m_iCameraManIndex);
            BroadcastEvent(msg);
            g_pGameEventManager->FreeEvent(msg);

            m_iPVSEntity = m_iCameraManIndex;
            m_nNextShotTick = m_nBroadcastTick + TIME_TO_TICKS(MIN_SHOT_LENGTH);
        }
    } else {
        RemoveEventsFromHistory(-1); // all

        AnalyzePlayers();

        AnalyzeCameras();

        StartRandomShot();
    }
}

// server.dll:0x86c9d0 (677 B)
void CHLTVDirector::StartNewShot() {
    // we can remove all events the
    int smallestTick = MAX(0, gpGlobals->m_nTickCount - TIME_TO_TICKS(HLTV_MAX_DELAY));
    RemoveEventsFromHistory(smallestTick);

    // if the delay time is to short for autodirector, just show next best thing
    if (m_fDelay < HLTV_MIN_DIRECTOR_DELAY) {
        StartInstantBroadcastShot();
        return;
    }

    if (m_iCameraMan > 0) {
        // camera man is on, check if he hasn't disabled it
        FinishCameraManShot();
        return;
    }

    if (StartCameraManShot()) {
        // now we have an active camera man, check in the future for events
        return;
    }

    // ok, no camera man active, now check how much time
    // we have for the next shot, if the time diff to the next
    // important event we have to switch to is too short (<2sec)
    // just extent the current shot and don't start a new one

    // check the next 8 seconds for interrupts/important events
    m_nNextShotTick = m_nBroadcastTick + TIME_TO_TICKS(MAX_SHOT_LENGTH);

    if (m_nBroadcastTick <= 0) {
        // game hasn't started yet, we are still in the broadcast delay hole
        IGameEvent* msg = g_pGameEventManager->CreateEvent("hltv_message", true);

        if (msg) {
            msg->SetString("text", "Please wait for broadcast to start ...");

            // send spectators the HLTV director command as a game event
            BroadcastEvent(msg);
            g_pGameEventManager->FreeEvent(msg);
        }

        StartBestFixedCameraShot(true);
        return;
    }

    int index = FindFirstEvent(m_nBroadcastTick);

    while (index != m_EventHistory.InvalidIndex()) {
        CHLTVGameEvent& dc = m_EventHistory[index];

        if (dc.m_Tick >= m_nNextShotTick)
            break; // we have searched enough

        // a camera man is using a camera
        if (strcmp(dc.m_Event->GetName(), "hltv_cameraman") == 0) {
            if (dc.m_Event->GetInt("index") > 0) {
                // stop the next cut when this cameraman starts recording
                m_nNextShotTick = dc.m_Tick;
                break;
            }
        }

        index = m_EventHistory.NextInorder(index);
    }

    float flDuration = TICKS_TO_TIME(m_nNextShotTick - m_nBroadcastTick);

    if (flDuration < MIN_SHOT_LENGTH)
        return; // not enough time for a new shot

    // find the most interesting game event for next shot
    CHLTVGameEvent* dc = FindBestGameEvent();

    if (dc) {
        // show the game event
        CreateShotFromEvent(dc);
    } else {
        // no interesting events found, start random shot
        StartRandomShot();
    }
}
