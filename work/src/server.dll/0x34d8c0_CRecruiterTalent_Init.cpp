// CRecruiterTalent::Init: the talent takes one off the owning player's reroll cost
// src: RTTI .?AVCRecruiterTalent@@ (slot 3 of the CDAC_Talent vtable)
#include "../../include/source2/server_dac_gamerules_w20.h"
#include "../../include/source2/server_dac_talent.h"
#include "../../include/source2/tier0/basetypes.h"

// server.dll:0x34d8c0
void CRecruiterTalent::Init(PlayerSlot_t unPlayerSlot, DACTalentDetail::CTalentDefInfo* pDef)
{
    CDAC_Talent::Init(unPlayerSlot, pDef);

    CDACPlayerState* pPlayerState = g_pDACGameRules->GetPlayerStateForModify(m_nPlayerSlot);
    pPlayerState->m_nRerollCost = Max(0, pPlayerState->m_nRerollCost - 1);
}
