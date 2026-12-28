#pragma once
// src: RTTI .?AVCTriggerPlayerMovement@@ : .?AVCBaseTrigger@@ (vtable server.dll:0xf89648); schema CTriggerPlayerMovement
//      (sizeof 0x7e0, no fields); public Source SDK 2013 game/server/triggers.cpp (names, spawn flags).

#include "server_trigger.h"

#define SF_TRIGGER_ONLY_PLAYER_ALLY_NPCS 0x10
#define SF_TRIGGER_MOVE_AUTODISABLE 0x80 // disable auto movement
#define SF_TRIGGER_AUTO_DUCK 0x800       // duck automatically
#define SF_TRIGGER_AUTO_WALK 0x1000
#define SF_TRIGGER_DISABLE_JUMP 0x2000

class CTriggerPlayerMovement : public CBaseTrigger {
public:
    bool PassesTriggerFilters(CBaseEntity* pOther) override; // slot 224 (+0x700)

    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0x981ba0 (196 B)
    // src: public SDK baseentity.h spawn flag accessors (CBaseEntity in the SDK)
    bool HasSpawnFlags(uint32_t nFlags) const { return (m_spawnflags & nFlags) != 0; }
    void AddSpawnFlags(uint32_t nFlags);
    void RemoveSpawnFlags(uint32_t nFlags);

    void EndTouch(CBaseEntity* pOther);                      // slot 119: server.dll:0x981d40 (205 B)
};
static_assert(sizeof(CTriggerPlayerMovement) == 0x7e0, "CTriggerPlayerMovement size");
