#pragma once
// src: RTTI CLogicGameEventListener, CGameEventListener, IGameEventListener2; schema CLogicGameEventListener
//      (server.dll.json: sizeof 0x490, base CLogicalEntity 0x440, fields from +0x450 after the CGameEventListener base)
// m_bEnabled is a networked variable (networkvar.h); the shared server_logic_game_event_listener.h declares it as a
// plain bool (frozen), so this TU declares the class itself.
#define SOURCE2_NO_GLOBAL_NEW
#include "../../../include/source2/server_entities.h"
#include "../../../include/source2/entity_io.h"
#include "../../../include/source2/gameeventlistener.h"
#include "networkvar.h"

extern "C" __declspec(dllimport) void Warning(const char* pMsg, ...); // src: imp tier0.dll!Warning
void FUN_00b38390(CEntityKeyValues* pKV, uint32_t nKeyHash);         // src: server.dll:0xb38390 (removes a key from the spawn key values; name unknown)

class CLogicGameEventListener : public CLogicalEntity, public CGameEventListener {
public:
    typedef CLogicGameEventListener ThisClass;
    CLogicGameEventListener();
    // slot 1: the implicit destructor, scalar deleting form server.dll:0x877510 (195 B)
    void Spawn(CEntityKeyValues* pKV); // vtable slot 7

    CEntityIOOutput m_OnEventFired;         // src: schema +0x450
    CUtlSymbolLarge m_iszGameEventName;   // src: schema +0x478
    CUtlSymbolLarge m_iszGameEventItem;   // src: schema +0x480
    CNetworkVar(bool, m_bEnabled);        // src: schema +0x488
    bool m_bStartEnabled;                 // src: schema +0x489
};
static_assert(offsetof(CLogicGameEventListener, m_OnEventFired) == 0x450, "CLogicGameEventListener::m_OnEventFired");
static_assert(offsetof(CLogicGameEventListener, m_bEnabled) == 0x488, "CLogicGameEventListener::m_bEnabled");
static_assert(offsetof(CLogicGameEventListener, m_bStartEnabled) == 0x489, "CLogicGameEventListener::m_bStartEnabled");
static_assert(sizeof(CLogicGameEventListener) == 0x490, "CLogicGameEventListener size");
