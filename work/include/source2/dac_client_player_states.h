#pragma once
// The public player states the client keeps, by player slot.
// src: client.dll:0x115a400 (inside CDACClientSimulation at +0x830, constructed by 0x667bf0; looked up by 0x6ac3b0). The
//      value offsets are the generated protobuf class CMsgPublicPlayerState: account_id +0xcc, is_human_player +0x124.
// The includer adds the generated dac_gamemessages.pb.h to its include path (/I work/protos/gen).
#include "dac_gamemessages.pb.h"
#include "source2/client_player_slot.h"
#include "source2/dac_client_simulation.h"
#include "source2/tier1/utlhashmaplarge.h"

extern CUtlHashMapLarge<PlayerSlot_t, const CMsgPublicPlayerState*> g_mapDACPublicPlayerStates; // src: client.dll:0x115a400; guess: name
extern uint32_t g_unLocalAccountID; // src: client.dll:0x10c9e2b

// guess: name. The account of the local player; offline games use a fixed id.
inline uint32_t GetLocalAccountID() {
    const uint32_t kOfflineAccountID = 123456;
    if (g_DACClientSimulation.m_bInOfflineMode)
        return kOfflineAccountID;
    return g_unLocalAccountID;
}

// The local player's slot: the human player whose account is the local one, slot 0
// when there is none.
// guess: name. src: an inline function of the client, expanded in client.dll:0x1a0160, 0x19f940 and other UI handlers.
inline PlayerSlot_t GetLocalPlayerSlot() {
    const uint32_t unAccountID = GetLocalAccountID();
    if (unAccountID != 0) {
        for (int i = 0; i < g_mapDACPublicPlayerStates.MaxElement(); ++i) {
            if (!g_mapDACPublicPlayerStates.IsValidIndex(i))
                continue;
            const CMsgPublicPlayerState* pPlayerState = g_mapDACPublicPlayerStates[i];
            if (pPlayerState->is_human_player() && pPlayerState->account_id() == unAccountID)
                return g_mapDACPublicPlayerStates.Key(i);
        }
    }
    return PlayerSlot_t();
}

// src: guess - member lookups use this simulation's mode and state map (client.dll:0x6736b0).
inline uint32_t CDACClientSimulation::GetLocalAccountID() const
{
    if (m_bInOfflineMode)
        return 123456u;
    return g_unLocalAccountID;
}

inline PlayerSlot_t CDACClientSimulation::GetLocalPlayerSlot() const
{
    const uint32_t account = GetLocalAccountID();
    if (!account)
        return PlayerSlot_t();
    for (int i = 0; i < m_mapPublicPlayerStates.MaxElement(); ++i) {
        if (!m_mapPublicPlayerStates.IsValidIndex(i))
            continue;
        const auto* state = m_mapPublicPlayerStates[i];
        if (state->is_human_player() && state->account_id() == account)
            return m_mapPublicPlayerStates.Key(i);
    }
    return PlayerSlot_t();
}
