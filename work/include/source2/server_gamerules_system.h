#pragma once
// src: RTTI (.?AVCGameRulesGameSystem@@ in server.dll);
//      str (`"SV"`, `"%s:  CGameRulesGameSystem::GameShutdown uninstalled game rules\n"`);
//      imp:tier0.dll!LoggingSystem_IsChannelEnabled, imp:tier0.dll!LoggingSystem_Log;
//      schema (work/schemas/server.dll.json via work/include/source2/server_entities.h)
// Standalone Source 2 server CGameRulesGameSystem header (reads server_entities.h read-only).

#include <stddef.h>
#include <stdint.h>

#include "server_entities.h"

extern int LOG_GAMERULES_SYS; // src: server.dll:0x127ebec

class IGameRulesLifecycle {
public:
    virtual void GrSlot0(); virtual void GrSlot1(); virtual void GrSlot2(); virtual void GrSlot3();
    virtual void GrSlot4(); virtual void GrSlot5(); virtual void GrSlot6(); virtual void GrSlot7();
    virtual void GrSlot8(); virtual void GrSlot9(); virtual void GrSlot10(); virtual void GrSlot11();
    virtual void Shutdown();                  // slot 12 (+0x60)
    virtual void GrSlot13(); virtual void GrSlot14(); virtual void GrSlot15();
    virtual void GrSlot16(); virtual void GrSlot17(); virtual void GrSlot18();
    virtual ~IGameRulesLifecycle() = default; // slot 19 (+0x98)
    virtual void GrSlot20();
    virtual void OnGameShutdown();            // slot 21 (+0xa8)
};

struct EventGameActivate_t;

class CGameRulesGameSystem {
public:
    void GameInit(const struct EventGameInit_t& msg); // server.dll:0x85c3a0 (494 B), slot 3 of the vtable
    void GameActivate(const EventGameActivate_t& msg); // server.dll:0x85c680 (388 B), slot 8 of the vtable
    void ShutdownEntities(void* pEvent); // server.dll:0x85c8d0 (111 B)
    void GameShutdown(); // server.dll:0x85c590 (132 B)
};

extern IGameRulesLifecycle* g_pGameRulesLifecycle; // src: server.dll:0x12b5fc0
