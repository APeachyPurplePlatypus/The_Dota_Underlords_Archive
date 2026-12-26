// src: RTTI (.?AVCFireSaleTalent@@ in server.dll, COL off=0x0);
//      str ("discount_amount", "increase_amount", "discount_keyword", "increase_keyword");
//      reads server_dac_talent_horns_of_plenty.h read-only.
// Reconstructed Source 2 server CFireSaleTalent methods (2 RVAs / 212 B):
//   Init   (0x350410, 56 B)
//   LoadKV (0x350370, 156 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_dac_talent_fire_sale.h"

// server.dll:0x350410 (56 B)
void CFireSaleTalent::Init(PlayerSlot_t nPlayerSlot, DACTalentDetail::CTalentDefInfo* pDef) {
    m_nPlayerSlot = nPlayerSlot;
    m_pDef = pDef;
    m_uItemDef = pDef->m_nTalentID;
    m_pTalentKV = pDef->m_pTalentKV;
    LoadKV();
    ApplyToPlayer();
}

// server.dll:0x350370 (156 B)
void CFireSaleTalent::LoadKV() {
    CDAC_Talent::LoadKV();
    m_nDiscountAmount = DACJullHappyHourDetail::KVGetInt(m_pTalentKV, "discount_amount", 0);
    m_nIncreaseAmount = DACJullHappyHourDetail::KVGetInt(m_pTalentKV, "increase_amount", 0);
    const char* pszDiscount = DACJullHappyHourDetail::KVGetString(m_pTalentKV, "discount_keyword", "", nullptr, 0);
    m_nDiscountKeyword = DACJullHappyHourDetail::ParseSynergyKeyword(pszDiscount);
    const char* pszIncrease = DACJullHappyHourDetail::KVGetString(m_pTalentKV, "increase_keyword", "", nullptr, 0);
    m_nIncreaseKeyword = DACJullHappyHourDetail::ParseSynergyKeyword(pszIncrease);
}
