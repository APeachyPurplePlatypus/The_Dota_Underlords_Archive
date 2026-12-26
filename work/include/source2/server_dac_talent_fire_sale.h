#pragma once
// src: RTTI (.?AVCFireSaleTalent@@ in server.dll, COL off=0x0);
//      str ("discount_amount", "increase_amount", "discount_keyword", "increase_keyword");
//      reads server_dac_talent.h read-only.
// Standalone Source 2 server CFireSaleTalent header.

#include <stddef.h>
#include <stdint.h>

#include "server_dac_talent.h"

// ---- CFireSaleTalent (base CDAC_Talent 0x68) ----
class CFireSaleTalent : public CDAC_Talent {
public:
    void ApplyToPlayer();                                                    // src: server.dll:0x350460
    void Init(PlayerSlot_t nPlayerSlot, DACTalentDetail::CTalentDefInfo* pDef);   // server.dll:0x350410 (56 B)
    void LoadKV() override;                                                  // server.dll:0x350370 (156 B)

    int32_t m_nDiscountAmount;   // +0x68
    int32_t m_nIncreaseAmount;   // +0x6c
    int32_t m_nDiscountKeyword;  // +0x70
    int32_t m_nIncreaseKeyword;  // +0x74
};
static_assert(offsetof(CFireSaleTalent, m_nDiscountAmount) == 0x68, "m_nDiscountAmount");
static_assert(offsetof(CFireSaleTalent, m_nIncreaseAmount) == 0x6c, "m_nIncreaseAmount");
static_assert(offsetof(CFireSaleTalent, m_nDiscountKeyword) == 0x70, "m_nDiscountKeyword");
static_assert(offsetof(CFireSaleTalent, m_nIncreaseKeyword) == 0x74, "m_nIncreaseKeyword");
static_assert(sizeof(CFireSaleTalent) == 0x78, "CFireSaleTalent size");
