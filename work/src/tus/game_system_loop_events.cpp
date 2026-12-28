// src: game/gamecore/igamesystem.cpp, compiled into client.dll and server.dll (str "%s:  IGameSystem::LoopPostInitAllSystems(start)");
//      the names of the two functions are in their log lines. game_system_loop_events_server.cpp builds the server copy.
#include "source2/gamesystem_events.h"
#include "source2/base_game_system_factory.h"
#include "source2/interfaces/iapp_system.h"

#ifdef GAME_DLL
#define LOOP_MODULE_NAME "SV"
#else
#define LOOP_MODULE_NAME "CL"
#endif

extern "C" __declspec(dllimport) void COM_TimestampedLog(const char* pszFormat, ...); // tier0.dll

struct GameSessionConfiguration_t;
class ILoopModePrerequisiteRegistry;

struct EventGamePostInit_t {
    const GameSessionConfiguration_t* m_pConfig;
    ILoopModePrerequisiteRegistry* m_pRegistry; // guess: type
};

struct EventGameActivate_t {
    const GameSessionConfiguration_t* m_pConfig;
    bool m_bBackgroundMap; // str "%s:  EventGameActivate_t: background map %s\n"
};

// src: RTTI (host.dll, base of CGameSystem2HostHook, vtable host.dll:0x33da48); lets host.dll follow the loops of the game modules
class IGameSystem2HostHook : public IAppSystem {
public:
    virtual void LoopInitAllSystems(const GameSessionConfiguration_t* pConfig, ILoopModePrerequisiteRegistry* pRegistry,
                                    CGameSystemEventDispatcher* pDispatcher) = 0;
    virtual void LoopShutdownAllSystems() = 0;
    virtual void LoopActivateAllSystems(const GameSessionConfiguration_t* pConfig, bool bBackgroundMap) = 0;
    virtual void LoopDeactivateAllSystems() = 0;
};

extern int LOG_GAMESYSTEM;                                  // src: client.dll:0x115ac8c, server.dll:0x127ebec; guess: name
extern bool g_bGameSystemInitFailed;                        // src: client.dll:0x1183128, server.dll:0x12a8970; guess: name
extern bool g_bGameSystemsActivated;                        // src: client.dll:0x1183144, server.dll:0x12a898c; guess: name
extern bool g_bCallHostHook;                                // src: client.dll:0x1182f84, server.dll:0x12a883c; guess: name
extern IGameSystem2HostHook* g_pGameSystem2HostHook;        // src: client.dll:0x111b630, server.dll:0x1253db0
extern CUtlVector<ActiveGameSystem_t> g_ActiveGameSystems;  // src: client.dll:0x10aac78, server.dll:0x11f30d8
extern CUtlVector<IGameSystem*> g_ActivatedGameSystems;     // src: client.dll:0x10aac48, server.dll:0x11f30a8; guess: name

// client.dll:0x296320, server.dll:0x3d9f40 (321 B)
bool LoopPostInitAllSystems(const GameSessionConfiguration_t* pConfig, ILoopModePrerequisiteRegistry* pRegistry) {
    COM_TimestampedLog("%s:  IGameSystem::LoopPostInitAllSystems(start)\n", LOOP_MODULE_NAME);
    g_bGameSystemInitFailed = false;

    EventGamePostInit_t msg = { pConfig, pRegistry };
    DispatchGameSystemEvent<EventGamePostInit_t, &IGameSystem::GamePostInit>(msg);

    const bool bFailed = g_bGameSystemInitFailed;
    g_bGameSystemInitFailed = false;
    COM_TimestampedLog("%s:  IGameSystem::LoopPostInitAllSystems(finish)\n", LOOP_MODULE_NAME);
    return !bFailed;
}

// client.dll:0x296470, server.dll:0x3da090 (822 B)
void LoopActivateAllSystems(const GameSessionConfiguration_t* pConfig, bool bBackgroundMap) {
    if (LoggingSystem_IsChannelEnabled(LOG_GAMESYSTEM, LS_WARNING)) {
        LoggingSystem_Log(LOG_GAMESYSTEM, LS_WARNING, "%s:  IGameSystem::LoopActivateAllSystems {\n", LOOP_MODULE_NAME);
    }
    if (g_bGameSystemsActivated) {
        return;
    }
    g_bGameSystemsActivated = true;

    const int nSystems = g_ActiveGameSystems.Count();
    for (int i = 0; i < nSystems; ++i) {
        IGameSystem* pSystem = g_ActiveGameSystems[i].m_pSystem;
        g_ActivatedGameSystems.AddToTail(pSystem);
    }

    if (g_bCallHostHook) {
        g_pGameSystem2HostHook->LoopActivateAllSystems(pConfig, bBackgroundMap);
    }

    EventGameActivate_t msg = { pConfig, bBackgroundMap };
    if (LoggingSystem_IsChannelEnabled(LOG_GAMESYSTEM, LS_MESSAGE)) {
        LoggingSystem_Log(LOG_GAMESYSTEM, LS_MESSAGE, "%s:  EventGameActivate_t: background map %s\n", LOOP_MODULE_NAME,
                          bBackgroundMap ? "true " : "false");
    }
    DispatchGameSystemEvent<EventGameActivate_t, &IGameSystem::GameActivate>(msg);

    if (LoggingSystem_IsChannelEnabled(LOG_GAMESYSTEM, LS_WARNING)) {
        LoggingSystem_Log(LOG_GAMESYSTEM, LS_WARNING, "%s:  } IGameSystem::LoopActivateAllSystems done\n", LOOP_MODULE_NAME);
    }
}
