// src: RTTI .?AVCTriggerPlayerMovement@@ (vtable server.dll:0xf89648 slots 7 and 119); str "*** trigger_playermovement
//      using obsolete spawnflag. ..."; public Source SDK 2013 game/server/triggers.cpp.
#include "source2/server_trigger_player_movement.h"
#include "include/networkvar_plain_member.h"

__declspec(dllimport) void DevMsg(const char* pMsg, ...); // src: imp tier0.dll!DevMsg

NETWORK_VAR_CHANGER(CPlayerLocalData, m_bAllowAutoMovement)
NETWORK_VAR_CHANGER(CBaseEntity, m_spawnflags)

// src: public SDK baseentity.h
inline void CTriggerPlayerMovement::AddSpawnFlags(uint32_t nFlags) { SetNetworkVar<CBaseEntity_NetworkVar_m_spawnflags>(m_spawnflags, m_spawnflags | nFlags); }
inline void CTriggerPlayerMovement::RemoveSpawnFlags(uint32_t nFlags) { SetNetworkVar<CBaseEntity_NetworkVar_m_spawnflags>(m_spawnflags, m_spawnflags & ~nFlags); }

// src: public SDK util_shared.h / player.h
inline CBasePlayer* ToBasePlayer(CBaseEntity* pEntity) {
    if (!pEntity || !pEntity->IsPlayer()) {
        return nullptr;
    }
    return static_cast<CBasePlayer*>(pEntity);
}

void InitTrigger(CBaseTrigger* pTrigger, const CEntityKeyValues* pKeyValues);      // src: server.dll:0x96f220 guess: name (first half of the SDK CBaseTrigger::InitTrigger)
void SpawnBaseTrigger(CBaseTrigger* pTrigger, const CEntityKeyValues* pKeyValues); // src: server.dll:0x96f7c0 guess: name

// server.dll:0x981ba0 (196 B)
void CTriggerPlayerMovement::Spawn(const CEntityKeyValues* pKeyValues) {
    if (HasSpawnFlags(SF_TRIGGER_ONLY_PLAYER_ALLY_NPCS)) {
        // @Note (toml 01-07-04): fix up spawn flag collision coding error. Remove at some point once all maps fixed up please!
        DevMsg("*** trigger_playermovement using obsolete spawnflag. Remove and reset with new value for \"Disable auto player movement\"\n");
        RemoveSpawnFlags(SF_TRIGGER_ONLY_PLAYER_ALLY_NPCS);
        AddSpawnFlags(SF_TRIGGER_MOVE_AUTODISABLE);
    }
    InitTrigger(this, pKeyValues);
    SpawnBaseTrigger(this, pKeyValues);
}

// server.dll:0x981d40 (205 B)
void CTriggerPlayerMovement::EndTouch(CBaseEntity* pOther) {
    if (!PassesTriggerFilters(pOther))
        return;

    CBasePlayer* pPlayer = ToBasePlayer(pOther);
    if (!pPlayer)
        return;

    if (HasSpawnFlags(SF_TRIGGER_AUTO_DUCK)) {
        pPlayer->m_afButtonForced &= ~(uint64_t)0x4; // IN_DUCK
    }
    if (HasSpawnFlags(SF_TRIGGER_AUTO_WALK)) {
        pPlayer->m_afButtonForced &= ~(uint64_t)0x10000; // IN_SPEED
    }
    if (HasSpawnFlags(SF_TRIGGER_DISABLE_JUMP)) {
        pPlayer->m_afButtonDisabled &= ~(uint64_t)0x2; // IN_JUMP
    }
    if (HasSpawnFlags(SF_TRIGGER_MOVE_AUTODISABLE)) {
        SetNetworkVar<CPlayerLocalData_NetworkVar_m_bAllowAutoMovement>(pPlayer->m_Local.m_bAllowAutoMovement, true);
    }
}
