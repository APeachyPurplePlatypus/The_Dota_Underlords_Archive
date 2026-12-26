// src: str "CEconItemSystem::Init" (client.dll:0xeb42a0), "scripts/items/items_game.txt" (0xeb42b8),
//      "item_schema_initialized" (0xeb4a08); public TF2 econ_item_system.cpp CEconItemSystem::Init;
//      client twin of server.dll:0x9c0870 (work/src/server.dll/0x9c0870_CEconItemSystem_Init.cpp).
// client.dll:0x918e20 (580 B).
#include <intrin.h>

#define CLIENT_DLL
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/econ_item_schema.h"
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

extern int LOG_CLIENT; // client.dll:0x115ac8c, default client logging channel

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

class CDACItemSchema : public CEconItemSchema {
public:
    CUtlHashMapLarge<int, void*> m_mapExtra; // +0x6c0 guess: DAC schema map (client.dll:0x918b80)
};
static_assert(sizeof(CDACItemSchema) == 0x718, "CDACItemSchema client size");

class CEconItemSystem {
public:
    virtual ~CEconItemSystem();
    void Init(); // client.dll:0x918e20

    CDACItemSchema m_itemSchema; // +0x008
    bool m_bSchemaInitialized;   // +0x720 guess: set true in client CEconItemSystem::Init
};
static_assert(offsetof(CEconItemSystem, m_itemSchema) == 0x08, "CEconItemSystem::m_itemSchema");
static_assert(offsetof(CEconItemSystem, m_bSchemaInitialized) == 0x720, "CEconItemSystem::m_bSchemaInitialized");

#define ITEMS_GAME_FILE "scripts/items/items_game.txt"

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
    if (LoggingSystem_IsChannelEnabled(LOG_CLIENT, LS_MESSAGE)) {
        LoggingSystem_Log(LOG_CLIENT, LS_MESSAGE, "%s:  parsing '" ITEMS_GAME_FILE "' took %.3f msec\n", "CL",
                          timer.GetMillisecondsF());
    }

    IGameEventManager2* pGameEventManager = g_pGameEventManager;
    m_bSchemaInitialized = true;
    IGameEvent* pEvent = pGameEventManager->CreateEvent("item_schema_initialized");
    if (pEvent) {
        g_pGameEventManager->FireEventClientSide(pEvent);
    }
}
