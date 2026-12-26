// src: RTTI (CDCGGameMovement vtable, server.dll:0x8523d0) + Source SDK CGameMovement::ReduceTimers
#define GAME_DLL
#include <stdint.h>
#include "source2/networkvar.h"

struct CServerGlobalVarsFrame {
    uint8_t m_aTimingHeader[0x0c];
    float m_flFrameTime;
};

extern CServerGlobalVarsFrame* g_pServerGlobals;

class CPlayerLocalData {
public:
    typedef CPlayerLocalData ThisClass;

    virtual ~CPlayerLocalData();
    virtual void NetworkStateChanged(uint32_t nOffset, int32_t nArrayIndex, ChangeAccessorFieldPathIndex_t path);

    uint8_t m_aLocalViewData[0x68];
    CNetworkVar(int32_t, m_nDuckTimeMsecs);      // +0x70
    CNetworkVar(int32_t, m_nDuckJumpTimeMsecs);  // +0x74
    CNetworkVar(int32_t, m_nJumpTimeMsecs);      // +0x78
};

class CBasePlayer {
public:
    uint8_t m_aEntityFields[0xa40];
    CPlayerLocalData m_Local;    // +0xa40 (+0xab0, +0xab4, +0xab8)
    uint8_t m_aPlayerFields[0x888];
    float m_flSwimSoundTime;     // +0x1348
};

class CDCGGameMovement {
public:
    void* m_pVTable;
    CBasePlayer* player;         // +0x08

    void ReduceTimers();
};

void CDCGGameMovement::ReduceTimers() {
    float frame_msec = 1000.0f * g_pServerGlobals->m_flFrameTime;
    int nFrameMsec = static_cast<int>(frame_msec);

    if (player->m_Local.m_nDuckTimeMsecs) {
        int nVal = player->m_Local.m_nDuckTimeMsecs - nFrameMsec;
        if (nVal < 0) {
            nVal = 0;
        }
        player->m_Local.m_nDuckTimeMsecs = nVal;
    }

    if (player->m_Local.m_nDuckJumpTimeMsecs) {
        int nVal = player->m_Local.m_nDuckJumpTimeMsecs - nFrameMsec;
        if (nVal < 0) {
            nVal = 0;
        }
        player->m_Local.m_nDuckJumpTimeMsecs = nVal;
    }

    if (player->m_Local.m_nJumpTimeMsecs) {
        int nVal = player->m_Local.m_nJumpTimeMsecs - nFrameMsec;
        if (nVal < 0) {
            nVal = 0;
        }
        player->m_Local.m_nJumpTimeMsecs = nVal;
    }

    if (player->m_flSwimSoundTime > 0.0f) {
        player->m_flSwimSoundTime -= frame_msec;
        if (player->m_flSwimSoundTime < 0.0f) {
            player->m_flSwimSoundTime = 0.0f;
        }
    }
}
