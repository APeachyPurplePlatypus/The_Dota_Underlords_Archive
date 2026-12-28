#pragma once
// src: RTTI (.?AVCHornsOfPlentyTalent@@ in server.dll, COL off=0x0);
//      str ("combine_offset", "increase_amount", "keyword");
//      reads server_dac_talent.h read-only.
// Standalone Source 2 server CHornsOfPlentyTalent header.

#include <stddef.h>
#include <stdint.h>

#include "server_dac_talent.h"

struct CDACUnitState; // dac_unit_state.h

// ---- CHornsOfPlentyTalent (base CDAC_Talent 0x68) ----
class CHornsOfPlentyTalent : public CDAC_Talent {
public:
    void ApplyToPlayer();                                                    // src: server.dll:0x350740
    void Init(PlayerSlot_t nPlayerSlot, DACTalentDetail::CTalentDefInfo* pDef);   // server.dll:0x350600 (56 B)
    void LoadKV() override;                                                  // server.dll:0x350590 (110 B)
    // server.dll:0x350650 (233 B), slot 10 of the vtable; the slot has a placeholder without parameters in CDAC_Talent.
    // guess: name, and the meaning of nRank: only the value 1 gets the offset
    int32_t GetCombineOffset(const CDACUnitState* pUnitState, int nRank);

    int32_t m_nCombineOffset;   // +0x68
    int32_t m_nIncreaseAmount;  // +0x6c
    int32_t m_nSynergyKeyword;  // +0x70
};
static_assert(offsetof(CHornsOfPlentyTalent, m_nCombineOffset) == 0x68, "m_nCombineOffset");
static_assert(offsetof(CHornsOfPlentyTalent, m_nIncreaseAmount) == 0x6c, "m_nIncreaseAmount");
static_assert(offsetof(CHornsOfPlentyTalent, m_nSynergyKeyword) == 0x70, "m_nSynergyKeyword");
static_assert(sizeof(CHornsOfPlentyTalent) == 0x78, "CHornsOfPlentyTalent size");
