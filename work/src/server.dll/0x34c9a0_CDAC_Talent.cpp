// src: RTTI (.?AVCDAC_Talent@@, .?AVCCheapFriendsAndFamilyDiscountTalent2@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_dac_talent.h);
//      str ("Failed to load an Underlord talent - could not find item id %d.").
// Reconstructed Source 2 server CDAC_Talent & CCheapFriendsAndFamilyDiscountTalent2 methods (2 RVAs / 173 B):
//   CDAC_Talent::LoadTalentFromItemDef        (0x34c9a0, 117 B)
//   CCheapFriendsAndFamilyDiscountTalent2::Init (0x34d780, 56 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#include "../../include/source2/server_dac_talent.h"

// server.dll:0x34c9a0 (117 B)
void CDAC_Talent::LoadTalentFromItemDef(void* pErrOut) {
    DACTalentCoreDetail::CTalentItemSchema* pSchema = DACTalentCoreDetail::GetItemSchema();
    DACTalentDetail::CTalentDefInfo* pDef = pSchema->m_Defs.FindItemDef(m_uItemDef, false);
    m_pDef = pDef;
    if (pDef && pDef->m_bIsTalentValid) {
        m_pTalentKV = pDef->m_pTalentKV;
        LoadKV();
    } else {
        DACTalentCoreDetail::FormatTalentError(
            pErrOut,
            "Failed to load an Underlord talent - could not find item id %d.",
            m_uItemDef);
    }
}

// server.dll:0x34d780 (56 B)
void CCheapFriendsAndFamilyDiscountTalent2::Init(PlayerSlot_t nPlayerSlot, DACTalentDetail::CTalentDefInfo* pDef) {
    m_nPlayerSlot = nPlayerSlot;
    m_pDef = pDef;
    m_uItemDef = static_cast<uint32_t>(pDef->m_nTalentID);
    m_pTalentKV = pDef->m_pTalentKV;
    LoadKV();
    ApplyToPlayer();
}
