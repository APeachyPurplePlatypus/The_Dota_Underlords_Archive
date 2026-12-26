// game/server/hltvdirector.cpp
// src: RTTI .?AVCHLTVDirector@@ (vtable server.dll:0xf45898 slot 5); str "hltv_message",
//      "Please wait for broadcast to start ..."; body = public Source SDK 2013 CHLTVDirector::StartDelayMessage.
// Compiled with canonical /GL LTCG (14.29.30148, --profile valve, /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include)
// so MSVC schedules the g_pGameEventManager2 load ahead of the m_nNextShotTick store (server.dll:0x86b2a9..0x86b2b0).
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/server_hltvdirector.h"

#define TIME_TO_TICKS(dt) ((int)(0.5f + (float)(dt) / gpGlobals->m_flTickInterval))
#define DEF_SHOT_LENGTH 5.0f // public SDK name (6 there); server.dll:0x86b27c reads 5.0f

// server.dll:0x86b260 (177 B, chained: 0x86b260 + 0x86b293 + 0x86b30b)
void CHLTVDirector::StartDelayMessage() {
    if (m_nNextShotTick > gpGlobals->m_nTickCount)
        return;

    // game hasn't started yet, we are still in the broadcast delay hole
    m_nNextShotTick = gpGlobals->m_nTickCount + TIME_TO_TICKS(DEF_SHOT_LENGTH);

    IGameEvent* msg = g_pGameEventManager2->CreateEvent("hltv_message", true);
    if (msg) {
        msg->SetString("text", "Please wait for broadcast to start ...");

        // send spectators the HLTV director command as a game event
        BroadcastEvent(msg);
        g_pGameEventManager2->FreeEvent(msg);
    }

    StartBestFixedCameraShot(true);
}
