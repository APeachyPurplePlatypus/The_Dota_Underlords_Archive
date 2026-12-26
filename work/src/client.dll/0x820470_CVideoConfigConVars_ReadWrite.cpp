// src: str "setting.%s", "Unable to read video config convar %s\n", "Unable to write video config convar %s\n"; called with the KeyValues of the video config at
//      client.dll:0x207c78 and 0x208443. The first argument is not read, and the callers do not set it.
#include "../../include/source2/tier1/convar.h"
#include "../../include/source2/tier1/keyvalues.h"


extern "C" __declspec(dllimport) bool LoggingSystem_IsChannelEnabled(int channelID, LoggingSeverity_t severity); // src: imp:tier0.dll!LoggingSystem_IsChannelEnabled
extern "C" __declspec(dllimport) int LoggingSystem_Log(int channelID, LoggingSeverity_t severity, const char* pMessageFormat, ...); // src: imp:tier0.dll!LoggingSystem_Log
// tier0 of this branch numbers its warnings 2 (tier1/utlmemory.h declares the older numbering)
static const LoggingSeverity_t LOG_SEVERITY_WARNING = static_cast<LoggingSeverity_t>(2);
extern int32_t g_nClientGeneralLogChannel; // src: client.dll:0x115ac8c
extern "C" __declspec(dllimport) int V_snprintf(char* pDest, int maxLen, const char* pFormat, ...); // src: imp:tier0.dll!V_snprintf

// guess: names. The convars that are kept in the video config.
struct VideoConfigConVars_t {
    const char* const* m_ppNames; // +0x00
    int m_nCount;                 // +0x08
};
extern VideoConfigConVars_t g_VideoConfigConVars; // src: client.dll:0x10a94b8

class CVideoConfigConVars { // guess: name
public:
    void Read(KeyValues* pConfig);
    void Write(KeyValues* pConfig);
};

// client.dll:0x820470 (322 B)
void CVideoConfigConVars::Read(KeyValues* pConfig) {
    if (!pConfig)
        return;
    for (int i = 0; i < g_VideoConfigConVars.m_nCount; i++) {
        const char* pszName = g_VideoConfigConVars.m_ppNames[i];
        ConVar* pVar = g_pCVar->FindVar(pszName);
        if (pVar) {
            char szKey[1024];
            V_snprintf(szKey, sizeof(szKey), "setting.%s", pszName);
            pVar->SetValue(pConfig->GetString(szKey, pVar->GetString()));
        } else if (LoggingSystem_IsChannelEnabled(g_nClientGeneralLogChannel, LOG_SEVERITY_WARNING)) {
            LoggingSystem_Log(g_nClientGeneralLogChannel, LOG_SEVERITY_WARNING, "Unable to read video config convar %s\n", pszName);
        }
    }
}

// client.dll:0x8205c0 (305 B)
void CVideoConfigConVars::Write(KeyValues* pConfig) {
    if (!pConfig)
        return;
    for (int i = 0; i < g_VideoConfigConVars.m_nCount; i++) {
        const char* pszName = g_VideoConfigConVars.m_ppNames[i];
        ConVar* pVar = g_pCVar->FindVar(pszName);
        if (pVar) {
            char szKey[1024];
            V_snprintf(szKey, sizeof(szKey), "setting.%s", pszName);
            pConfig->SetString(szKey, pVar->GetString());
        } else if (LoggingSystem_IsChannelEnabled(g_nClientGeneralLogChannel, LOG_SEVERITY_WARNING)) {
            LoggingSystem_Log(g_nClientGeneralLogChannel, LOG_SEVERITY_WARNING, "Unable to write video config convar %s\n", pszName);
        }
    }
}
