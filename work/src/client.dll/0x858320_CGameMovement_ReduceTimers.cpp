// src: RTTI .?AVCDCGGameMovement@@ slot 60 = CGameMovement::ReduceTimers (client.dll:0x858320, 213 B).
//      Body: public Source SDK 2013 game/shared/gamemovement.cpp; the duck and jump timers are client networked variables
//      (stored only when they change) and stop at zero.
//      Leaf function without a .pdata entry: the comparators cannot verify it, so it has no row in data/matches.
#include "../../include/source2/client_gamemovement.h"

static inline uint32_t DecayTimer(uint32_t nTimer, int nMsec)
{
    int nLeft = nTimer - nMsec;
    if (nLeft < 0) {
        nLeft = 0;
    }
    return nLeft;
}

void CGameMovement::ReduceTimers()
{
    float frame_msec = 1000.0f * gpGlobals->m_flFrameTime;
    int nFrameMsec = (int)frame_msec;

    if (player->m_Local.m_nDuckTimeMsecs > 0) {
        SetNetworkedValue(player->m_Local.m_nDuckTimeMsecs, DecayTimer(player->m_Local.m_nDuckTimeMsecs, nFrameMsec));
    }
    if (player->m_Local.m_nDuckJumpTimeMsecs > 0) {
        SetNetworkedValue(player->m_Local.m_nDuckJumpTimeMsecs, DecayTimer(player->m_Local.m_nDuckJumpTimeMsecs, nFrameMsec));
    }
    if (player->m_Local.m_nJumpTimeMsecs > 0) {
        SetNetworkedValue(player->m_Local.m_nJumpTimeMsecs, DecayTimer(player->m_Local.m_nJumpTimeMsecs, nFrameMsec));
    }
    if (player->m_flSwimSoundTime > 0) {
        player->m_flSwimSoundTime -= frame_msec;
        if (player->m_flSwimSoundTime < 0) {
            player->m_flSwimSoundTime = 0;
        }
    }
}
