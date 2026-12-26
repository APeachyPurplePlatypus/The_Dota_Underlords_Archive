// src: RTTI CTonemapController2; str "InputEnable", "InputDisable" (datadesc input table server.dll:0x1151d68)
#include "include/w166_tonemap_controller2.h"
#include "source2/server_entity_index_lookup.h"

// The player's list of active tonemap controllers (CBasePlayer +0xca8). guess: names
void AddTonemapController(CBasePlayer* pPlayer, CTonemapController2* pController);    // src: server.dll:0x8e71b0
void RemoveTonemapController(CBasePlayer* pPlayer, CTonemapController2* pController); // src: server.dll:0x8e7340

// guess: name. The activator when it is a player
inline CBasePlayer* ActivatingPlayer(const CEntityInputData& inputdata) {
    CBaseEntity* pActivator = static_cast<CBaseEntity*>(inputdata.m_pActivator);
    return pActivator ? dynamic_cast<CBasePlayer*>(pActivator) : nullptr;
}

// server.dll:0x3c0210. For the activating player, or for every player
void CTonemapController2::InputEnable(const CEntityInputData& inputdata) {
    CBasePlayer* pActivator = ActivatingPlayer(inputdata);
    if (pActivator) {
        AddTonemapController(pActivator, this);
        return;
    }
    for (int i = 1; i <= gpGlobals->m_nMaxClients; i++) {
        CBasePlayer* pPlayer = UTIL_PlayerByIndex(i);
        if (pPlayer)
            AddTonemapController(pPlayer, this);
    }
}

// server.dll:0x3c0310
void CTonemapController2::InputDisable(const CEntityInputData& inputdata) {
    CBasePlayer* pActivator = ActivatingPlayer(inputdata);
    if (pActivator) {
        RemoveTonemapController(pActivator, this);
        return;
    }
    for (int i = 1; i <= gpGlobals->m_nMaxClients; i++) {
        CBasePlayer* pPlayer = UTIL_PlayerByIndex(i);
        if (pPlayer)
            RemoveTonemapController(pPlayer, this);
    }
}
