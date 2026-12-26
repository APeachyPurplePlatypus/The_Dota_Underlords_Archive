#include "source2/server_dac_gm_classic.h"
#include "source2/dac_game_manager.h"
#include "source2/dac_definitions.h"

// src: guess - collect round numbers in wave definition order (server.dll:0x1d72b0).
CUtlVector<int> CDAC_GM_Classic::GetWaveRounds() const {
    auto* manager = g_pDACGameManager;
    CUtlVector<int> rounds;
    const auto* waves = static_cast<const CUtlVector<DAC_WaveData_t*>*>(manager->GetWaveDefinitions());
    for (const auto* wave : *waves)
        rounds.AddToTail(wave->m_nRound);
    return rounds;
}
