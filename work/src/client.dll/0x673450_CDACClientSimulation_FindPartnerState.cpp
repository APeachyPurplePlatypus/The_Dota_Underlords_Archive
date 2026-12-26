// src: guess - CDACClientSimulation member (its global object client.dll:0x1159bd0 is passed, e.g. at 0x67fd11); finds the other
//      player with the same lobby_team. CDAC_UI_SendUnitBar::UpdateTeammate (RTTI .?AVCDAC_UI_SendUnitBar@@) has it expanded.
// client.dll:0x673450 CDACClientSimulation::FindPartnerState is the out-of-line copy of the inline function in this header:
#define CLIENT_DLL
#include "source2/client_dac_partner_state.h"
#include "include/p3_dac_ui_factory_panels.h"

// src: explicit instantiation in 0x6ac3b0_CUtlHashMapLarge_PlayerSlot_Find.cpp
extern template int CUtlHashMapLarge<PlayerSlot_t, const CMsgPublicPlayerState*>::Find(const PlayerSlot_t&) const;

// client.dll:0x1fbf20
void CDAC_UI_SendUnitBar::UpdateTeammate() {
    PlayerSlot_t slot = GetLocalPlayerSlot();
    int i = g_mapDACPublicPlayerStates.Find(slot);
    const CMsgPublicPlayerState* pPlayerState = i != -1 ? g_mapDACPublicPlayerStates[i] : nullptr;
    if (pPlayerState)
        m_pTeammate = g_DACClientSimulation.FindPartnerState(pPlayerState);
}
