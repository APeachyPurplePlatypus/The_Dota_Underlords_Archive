// src: str "CDACCS_Setup::GetPreviewPlayerState" (client.dll:0xe39708) with the file name and lines of its asserts
#define CLIENT_DLL
#include "source2/dac_client_player_lookup.h"
#include "source2/client_dac_partner_state.h"
#include "source2/client_dac_cs_setup.h"
#include "source2/tier0/dbg.h"

#define DAC_CS_SETUP_CPP "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\client\\dac\\dac_cs_setup.cpp"

// guess: name
static inline const CMsgPublicPlayerState* FindOpponentState(int nPlayerSlot) {
    PlayerSlot_t slot;
    slot.m_nSlot = static_cast<uint8_t>(nPlayerSlot);
    return slot.m_nSlot ? FindPublicPlayerState(slot) : nullptr;
}

// client.dll:0x681080
const CMsgPublicPlayerState* CDACCS_Setup::GetPreviewPlayerState(const CMsgPublicPlayerState& playerState,
                                                                 const CMsgPublicPlayerState* pLocalPlayerState) {
    const CMsgGameModeState& msgGameModeState = m_pSimulation->m_GameModeState;
    bool bIsLocalPlayer = pLocalPlayerState && pLocalPlayerState->player_slot() == m_PlayerState.player_slot();

    switch (m_pSimulation->m_nGameMode) {
    case k_EDACGameMode_Duos:
        if (bIsLocalPlayer)
            return m_pSimulation->FindPartnerState(pLocalPlayerState);
        break;
    case k_EDACGameMode_Sandbox:
        AssertAt(msgGameModeState.has_details_sandbox(), DAC_CS_SETUP_CPP, 395);
        return FindOpponentState(msgGameModeState.details_sandbox().opponent_player_slot());
    case k_EDACGameMode_Puzzle:
        AssertAt(msgGameModeState.has_details_puzzle(), DAC_CS_SETUP_CPP, 399);
        return FindOpponentState(msgGameModeState.details_puzzle().opponent_player_slot());
    case k_EDACGameMode_Tutorial:
        AssertAt(msgGameModeState.has_details_tutorial(), DAC_CS_SETUP_CPP, 403);
        return FindOpponentState(msgGameModeState.details_tutorial().opponent_player_slot());
    case k_EDACGameMode_Streetfight:
        AssertAt(msgGameModeState.has_details_streetfight(), DAC_CS_SETUP_CPP, 407);
        return FindOpponentState(msgGameModeState.details_streetfight().opponent_player_slot());
    }

    const CMsgMatchState* pMatchState = m_pSimulation->m_pMatchState;
    uint32_t nRoundState = pMatchState ? pMatchState->round_state() : 0;
    if (playerState.has_next_combat_opponent_neutral_wave() && nRoundState <= 1) {
        uint32_t unNeutralWave = playerState.next_combat_opponent_neutral_wave();
        if (m_unSyntheticNeutralWave != unNeutralWave) {
            UpdateSyntheticNeutralPlayer(unNeutralWave);
            m_unSyntheticNeutralWave = unNeutralWave;
        }
        return &m_SyntheticNeutralPlayer;
    }
    return nullptr;
}
