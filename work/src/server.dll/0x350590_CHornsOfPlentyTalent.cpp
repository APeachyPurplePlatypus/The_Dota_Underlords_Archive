// src: RTTI (.?AVCHornsOfPlentyTalent@@ in server.dll, COL off=0x0);
//      str ("combine_offset", "increase_amount", "keyword");
//      reads server_dac_modifier_jull_happyhour.h read-only.
// Reconstructed Source 2 server CHornsOfPlentyTalent methods (2 RVAs / 166 B):
//   Init   (0x350600, 56 B)
//   LoadKV (0x350590, 110 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_dac_talent_horns_of_plenty.h"

// server.dll:0x350600 (56 B)
void CHornsOfPlentyTalent::Init(PlayerSlot_t nPlayerSlot, DACTalentDetail::CTalentDefInfo* pDef) {
    m_nPlayerSlot = nPlayerSlot;
    m_pDef = pDef;
    m_uItemDef = pDef->m_nTalentID;
    m_pTalentKV = pDef->m_pTalentKV;
    LoadKV();
    ApplyToPlayer();
}

// server.dll:0x350590 (110 B)
void CHornsOfPlentyTalent::LoadKV() {
    CDAC_Talent::LoadKV();
    m_nCombineOffset = DACJullHappyHourDetail::KVGetInt(m_pTalentKV, "combine_offset", 0);
    m_nIncreaseAmount = DACJullHappyHourDetail::KVGetInt(m_pTalentKV, "increase_amount", 0);
    const char* pszKeyword = DACJullHappyHourDetail::KVGetString(m_pTalentKV, "keyword", "", nullptr, 0);
    m_nSynergyKeyword = DACJullHappyHourDetail::ParseSynergyKeyword(pszKeyword);
}
