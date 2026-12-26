// game/server/hltvdirector.cpp
// src: RTTI CHLTVDirector (IGameSystem vtable at +0x10, slot 25); body = public Source SDK 2013
//      CHLTVDirector::FrameUpdatePostEntityThink.
// server.dll:0x86b1b0 (172 B)
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/server_hltvdirector.h"

#define TIME_TO_TICKS(dt) ((int)(0.5f + (float)(dt) / gpGlobals->m_flTickInterval))

void CHLTVDirector::v25() {
    if (!m_pHLTVServer)
        return; // don't do anything

    // This function is called each tick
    UpdateSettings(); // update settings from cvars

    if ((m_nNextAnalyzeTick < gpGlobals->m_nTickCount) && (m_fDelay >= HLTV_MIN_DIRECTOR_DELAY)) {
        m_nNextAnalyzeTick = gpGlobals->m_nTickCount + TIME_TO_TICKS(0.5f);

        AnalyzePlayers();

        AnalyzeCameras();
    }

    if (m_nBroadcastTick <= 0) {
        // game start is still in delay loop
        StartDelayMessage();
    } else if (m_nNextShotTick <= m_nBroadcastTick) {
        // game is being broadcasted, generate new shot
        StartNewShot();
    }
}
