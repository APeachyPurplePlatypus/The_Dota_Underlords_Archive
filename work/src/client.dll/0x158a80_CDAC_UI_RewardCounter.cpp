// src: guess - panel handling DACUpdateLocalPlayerData (registration at client.dll:0x15014a).
#include "source2/dac_client_player_states.h"
#include "source2/client_convar_m_pitch.h"
#include "source2/panorama/panel2d.h"

// src: guess - simulation +0x888 (client.dll:0x115a458). The reward count at +0x84
// belongs to CMsgPrivatePlayerState. The slot lookup shares 0x6ac3b0 with public states.
extern CUtlHashMapLarge<PlayerSlot_t, CMsgPrivatePlayerState*> g_mapDACPrivatePlayerStates;
extern template int CUtlHashMapLarge<PlayerSlot_t, CMsgPrivatePlayerState*>::Find(const PlayerSlot_t&) const;

class CDAC_UI_RewardCounter : public panorama::CPanel2D {
public:
    bool OnUpdateLocalPlayerData();
};

bool CDAC_UI_RewardCounter::OnUpdateLocalPlayerData()
{
    const auto& simulation = g_DACClientSimulation;
    if (!simulation.m_bIsListenServerGame)
        return true;
    if (simulation.m_nGameMode != 5) {
        if (!g_pMpitchSvCheats)
            g_pMpitchSvCheats = g_pMpitchCvarSystem->FindVar("sv_cheats");
        if (!simulation.m_bInDeveloperMode && !g_pMpitchSvCheats->m_pParent->m_nValue)
            return true;
    }

    const PlayerSlot_t slot = GetLocalPlayerSlot();
    const int index = g_mapDACPrivatePlayerStates.Find(slot);
    if (index != g_mapDACPrivatePlayerStates.InvalidIndex()) {
        const auto* state = g_mapDACPrivatePlayerStates.Element(index);
        if (state)
            SetDialogVariable("unclaimed_reward_count", state->unclaimed_reward_count());
    }
    return true;
}
