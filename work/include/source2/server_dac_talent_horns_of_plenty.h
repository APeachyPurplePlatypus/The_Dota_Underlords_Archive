#pragma once
// src: RTTI (.?AVCHornsOfPlentyTalent@@ in server.dll, COL off=0x0);
//      str ("combine_offset", "increase_amount", "keyword");
//      reads server_dac_talent.h read-only.
// Standalone Source 2 server CHornsOfPlentyTalent header.

#include <stddef.h>
#include <stdint.h>

#include "server_dac_talent.h"

// ---- CHornsOfPlentyTalent (base CDAC_Talent 0x68) ----
class CHornsOfPlentyTalent : public CDAC_Talent {
public:
    void ApplyToPlayer();                                                    // src: server.dll:0x350740
    void Init(PlayerSlot_t nPlayerSlot, DACTalentDetail::CTalentDefInfo* pDef);   // server.dll:0x350600 (56 B)
    void LoadKV() override;                                                  // server.dll:0x350590 (110 B)

    int32_t m_nCombineOffset;   // +0x68
    int32_t m_nIncreaseAmount;  // +0x6c
    int32_t m_nSynergyKeyword;  // +0x70
};
static_assert(offsetof(CHornsOfPlentyTalent, m_nCombineOffset) == 0x68, "m_nCombineOffset");
static_assert(offsetof(CHornsOfPlentyTalent, m_nIncreaseAmount) == 0x6c, "m_nIncreaseAmount");
static_assert(offsetof(CHornsOfPlentyTalent, m_nSynergyKeyword) == 0x70, "m_nSynergyKeyword");
static_assert(sizeof(CHornsOfPlentyTalent) == 0x78, "CHornsOfPlentyTalent size");
