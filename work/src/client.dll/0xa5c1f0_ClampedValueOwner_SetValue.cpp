// src: imp:tier0.dll!LoggingSystem_IsChannelEnabled,LoggingSystem_Log - clamp float >= 0, store at +0xdcc, log on change (client.dll:0xa5c1f0)
#include <stdint.h>

extern "C" {
__declspec(dllimport) bool LoggingSystem_IsChannelEnabled(int nChannelId, int nSeverity);
__declspec(dllimport) void LoggingSystem_Log(int nChannelId, int nSeverity, const char* pszFormat, ...);
}

extern int g_nLogChannel; // src: client.dll:0x111b278
extern const char g_szLogFmt[]; // src: client.dll:0xcacc10

struct ClampedValueOwner {
    uint32_t m_Words[0xdcc / 4];
    float m_flValue;

    // src: guess - update non-negative float value and log change when enabled
    void SetValue(float flValue);
};

void ClampedValueOwner::SetValue(float flValue) {
    if (flValue < 0.0f) {
        flValue = 0.0f;
    }
    if (flValue != m_flValue) {
        m_flValue = flValue;
        if (LoggingSystem_IsChannelEnabled(g_nLogChannel, 1)) {
            LoggingSystem_Log(g_nLogChannel, 1, g_szLogFmt, static_cast<double>(m_flValue));
        }
    }
}