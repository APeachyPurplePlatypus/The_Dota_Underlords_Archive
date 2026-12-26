// src: RTTI (CBaseGameStats_Driver, server.dll:0x861e70) + str "Game paused time showing up negative (rt %f pausestart %f)\n"
#include <stddef.h>
#include <stdint.h>

extern "C" __declspec(dllimport) void Warning(const char* pMsg, ...);

struct CGameStatsGlobalVars {
    float m_flRealTime;  // +0x00
    int32_t m_nFrameCount;
    float m_flAbsFrameTime;
    float m_flFrameTime; // +0x0c
};

extern CGameStatsGlobalVars* gpGlobals;

class CBaseGameStats_Driver {
public:
    uint8_t m_aPrefixFields[0x130f]; // +0x00..+0x130f
    bool m_bRecordingActive;         // +0x130f
    uint8_t m_aMidFieldsA[0x10];     // +0x1310..+0x1320
    float m_flTotalPausedTime;       // +0x1320
    uint8_t m_aMidFieldsB[0x354];    // +0x1324..+0x1678
    bool m_bPaused;                  // +0x1678
    uint8_t m_aPauseAlign[3];        // +0x1679..+0x167c
    float m_flPauseStartTime;        // +0x167c

    void UpdatePauseTracking();
};
static_assert(offsetof(CBaseGameStats_Driver, m_bRecordingActive) == 0x130f, "m_bRecordingActive");
static_assert(offsetof(CBaseGameStats_Driver, m_flTotalPausedTime) == 0x1320, "m_flTotalPausedTime");
static_assert(offsetof(CBaseGameStats_Driver, m_bPaused) == 0x1678, "m_bPaused");
static_assert(offsetof(CBaseGameStats_Driver, m_flPauseStartTime) == 0x167c, "m_flPauseStartTime");

void CBaseGameStats_Driver::UpdatePauseTracking() {
    bool bPaused = (gpGlobals->m_flFrameTime == 0.0f);
    if (!m_bRecordingActive) {
        m_flPauseStartTime = 0.0f;
        return;
    }

    if (m_bPaused != bPaused) {
        if (bPaused) {
            m_flPauseStartTime = gpGlobals->m_flRealTime;
        } else if (m_flPauseStartTime != 0.0f) {
            float flRealTime = gpGlobals->m_flRealTime;
            float flPauseDuration = flRealTime - m_flPauseStartTime;
            if (flPauseDuration < 0.0f) {
                Warning("Game paused time showing up negative (rt %f pausestart %f)\n",
                        static_cast<double>(flRealTime), static_cast<double>(m_flPauseStartTime));
                flPauseDuration = 0.0f;
            }
            m_flTotalPausedTime += flPauseDuration;
            m_flPauseStartTime = 0.0f;
        }
        m_bPaused = bPaused;
    }
}
