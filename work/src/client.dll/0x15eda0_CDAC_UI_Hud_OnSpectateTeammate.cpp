// src: event "DACSpectateTeammate" (0x10a8d0c), registered by the constructor of CDAC_UI_Hud (client.dll:0x15077a): back to the own board, or in a duos match
//      from the own board to the partner's. FindPartnerState (0x673450) is called here, not expanded.
#define CLIENT_DLL
#include "source2/dac_client_player_states.h"
#include "source2/client_panorama_social_hud_handlers.h"

// src: explicit instantiation in 0x6ac3b0_CUtlHashMapLarge_PlayerSlot_Find.cpp
extern template int CUtlHashMapLarge<PlayerSlot_t, CMsgPublicPlayerState*>::Find(const PlayerSlot_t&) const;

extern PlayerSlot_t g_LocalPlayerSlot; // src: client.dll:0x115a7d9

// client.dll:0x15eda0
bool CDAC_UI_Hud::OnSpectateTeammate() {
    if (!(g_DACClientSimulation.GetLocalPlayerSlot() == g_LocalPlayerSlot)) {
        ReturnFromSpectating();
        return true;
    }
    if (g_DACClientSimulation.m_nGameMode == k_EDACGameMode_Duos) {
        PlayerSlot_t slot = g_DACClientSimulation.GetLocalPlayerSlot();
        auto& states = g_DACClientSimulation.m_mapPublicPlayerStates;
        int i = states.Find(slot);
        const CMsgPublicPlayerState* pPlayerState = i != states.InvalidIndex() ? states[i] : nullptr;
        if (pPlayerState) {
            if (const CMsgPublicPlayerState* pPartnerState = g_DACClientSimulation.FindPartnerState(pPlayerState)) {
                PlayerSlot_t partnerSlot;
                partnerSlot.m_nSlot = static_cast<uint8_t>(pPartnerState->player_slot());
                if (partnerSlot.m_nSlot != 0)
                    SpectatePlayer(partnerSlot);
            }
        }
    }
    return true;
}
