#pragma once
// The client's view of the setup phase of a round (dac_cs_setup.cpp).
// src: str "CDACCS_Setup::GetPreviewPlayerState" (client.dll:0xe39708), "CDACCS_Setup::UpdateSyntheticNeutralPlayer" (0xe396a8)
#include <stddef.h>
#include <stdint.h>

#include "dac_gamemessages.pb.h"

#include "dac_client_simulation.h"

// guess: member names
class CDACCS_Setup {
public:
    // The player whose units stand on the other half of the board while the local player prepares.
    const CMsgPublicPlayerState* GetPreviewPlayerState(const CMsgPublicPlayerState& playerState,
                                                       const CMsgPublicPlayerState* pLocalPlayerState); // src: client.dll:0x681080
    void UpdateSyntheticNeutralPlayer(uint32_t unNeutralWave);                                          // src: client.dll:0x680e40

    void* m_pUnk00;                                 // +0x000 not read here
    CDACClientSimulation* m_pSimulation;            // +0x008
    uint8_t m_Opaque10[0x190];                      // +0x010 // RULE-EXCEPTION: filler-member, members not reconstructed yet
    CMsgPublicPlayerState m_PlayerState;            // +0x1a0
    uint8_t m_Opaque328[0x54];                      // +0x328 // RULE-EXCEPTION: filler-member, members not reconstructed yet
    uint32_t m_unSyntheticNeutralWave;              // +0x37c
    CMsgPublicPlayerState m_SyntheticNeutralPlayer; // +0x380
};
static_assert(offsetof(CDACCS_Setup, m_pSimulation) == 0x08, "CDACCS_Setup::m_pSimulation");
static_assert(offsetof(CDACCS_Setup, m_PlayerState) == 0x1a0, "CDACCS_Setup::m_PlayerState");
static_assert(offsetof(CDACCS_Setup, m_unSyntheticNeutralWave) == 0x37c, "CDACCS_Setup::m_unSyntheticNeutralWave");
static_assert(offsetof(CDACCS_Setup, m_SyntheticNeutralPlayer) == 0x380, "CDACCS_Setup::m_SyntheticNeutralPlayer");
