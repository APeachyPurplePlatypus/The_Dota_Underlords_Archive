// src: mac552 __PRETTY_FUNCTION__ "const CDACPlayerState *CDAC_GM_Duos::GetPartner(const CDACPlayerState *) const";
//      str "CDAC_GM_Duos::GetPartner", "iMap != m_mapPlayerStateToPartnerPlayerState.InvalidIndex()"
//      (assert site server.dll:0xccb6a8: dac_gm_duos.cpp line 242).
// server.dll:0x1d8ab0 (322 B). Area game.
#include "../../include/source2/server_gamemodes.h"

#define DAC_GM_DUOS_FILE "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\server\\dac\\gamemodes\\dac_gm_duos.cpp" // src: assert site record server.dll:0xccb6a8

const CDACPlayerState* CDAC_GM_Duos::GetPartner(const CDACPlayerState* pPlayerState) const
{
    int iMap = m_mapPlayerStateToPartnerPlayerState.Find(pPlayerState);
    AssertAt(iMap != m_mapPlayerStateToPartnerPlayerState.InvalidIndex(), DAC_GM_DUOS_FILE, 242);
    return m_mapPlayerStateToPartnerPlayerState[iMap];
}
