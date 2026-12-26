// src: str "CEconItemSystem::Init"; public TF2 econ_item_system.cpp
#include <intrin.h>

#define SOURCE2_NO_GLOBAL_NEW
#include "source2/econ_item_system.h"
#include "source2/gameeventmanager.h"
#include "source2/tier1/utlstring.h"

struct HangWatchdogScope_t { // guess: name
    const char* m_pszName; // +0x00
    bool m_bActive;        // +0x08
};
extern "C" {
__declspec(dllimport) void HangWatchdogInternal_BeginScope(HangWatchdogScope_t* pScope); // tier0.dll
__declspec(dllimport) void HangWatchdogInternal_EndScope(HangWatchdogScope_t* pScope);
__declspec(dllimport) uint64_t Plat_GetCPUFrequency();
__declspec(dllimport) void Msg(const char* pMsg, ...);
__declspec(dllimport) void LoggingSystem_Log(int nChannelID, LoggingSeverity_t eSeverity, const char* pMsg, ...);
}

extern int LOG_SPAWNGROUP; // server.dll:0x127ebec, the default channel of the server module

class CHangWatchdogScope : public HangWatchdogScope_t { // guess: name
public:
    explicit CHangWatchdogScope(const char* pszName) {
        m_pszName = pszName;
        m_bActive = false;
        HangWatchdogInternal_BeginScope(this);
    }
    ~CHangWatchdogScope() { HangWatchdogInternal_EndScope(this); }
};

// src: public tier0/fasttimer.h (CFastTimer, CCycleCount::GetMillisecondsF)
class CFastTimer {
public:
    void Start() { m_ulCycles = __rdtsc(); }
    void End() { m_ulCycles = __rdtsc() - m_ulCycles; }
    double GetMillisecondsF() const { return static_cast<double>(m_ulCycles) * (1000.0 / static_cast<double>(Plat_GetCPUFrequency())); }

private:
    uint64_t m_ulCycles;
};

#define ITEMS_GAME_FILE "scripts/items/items_game.txt"

// server.dll:0x9c0870 (555 B)
void CEconItemSystem::Init() {
    CHangWatchdogScope hangWatchdogScope("CEconItemSystem::Init");

    CFastTimer timer;
    timer.Start();
    {
        CUtlVector<CUtlString> vecErrors;
        m_itemSchema.BInit(ITEMS_GAME_FILE, "MOD", &vecErrors);
        for (const CUtlString& sError : vecErrors) {
            Msg("%s", sError.Get());
        }
    }
    timer.End();
    if (LoggingSystem_IsChannelEnabled(LOG_SPAWNGROUP, LS_MESSAGE)) {
        LoggingSystem_Log(LOG_SPAWNGROUP, LS_MESSAGE, "%s:  parsing '" ITEMS_GAME_FILE "' took %.3f msec\n", "SV",
                          timer.GetMillisecondsF());
    }

    IGameEvent* pEvent = g_pGameEventManager->CreateEvent("item_schema_initialized");
    if (pEvent) {
        g_pGameEventManager->FireEvent(pEvent, true);
    }
}
