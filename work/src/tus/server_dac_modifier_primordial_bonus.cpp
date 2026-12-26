// src: RTTI; server.dll:0x14aa50, 0x14b480 (OnCreated)

#include "../server.dll/include/dac_modifier_events.h"
#include "source2/server_dac_gamerules_w20.h"

class CDAC_Modifier_Enigma_Primordial_Bonus : public CDAC_Modifier {
public:
    int GetBonusLevel(CDAC_NPC* pUnit); // src: server.dll:0x14aa50; guess: names

    int32_t m_eAllianceKeyword;  // +0x840, OnCreated stores 33; guess: names
    bool m_bNeedsKeyword;        // +0x844
    int32_t m_eNeededKeyword;    // +0x848
    bool m_bExcludesKeyword;     // +0x84c
    int32_t m_eExcludedKeyword;  // +0x850
};
static_assert(offsetof(CDAC_Modifier_Enigma_Primordial_Bonus, m_eAllianceKeyword) == 0x840, "CDAC_Modifier_Enigma_Primordial_Bonus::m_eAllianceKeyword offset");
static_assert(offsetof(CDAC_Modifier_Enigma_Primordial_Bonus, m_bNeedsKeyword) == 0x844, "CDAC_Modifier_Enigma_Primordial_Bonus::m_bNeedsKeyword offset");
static_assert(offsetof(CDAC_Modifier_Enigma_Primordial_Bonus, m_eNeededKeyword) == 0x848, "CDAC_Modifier_Enigma_Primordial_Bonus::m_eNeededKeyword offset");
static_assert(offsetof(CDAC_Modifier_Enigma_Primordial_Bonus, m_bExcludesKeyword) == 0x84c, "CDAC_Modifier_Enigma_Primordial_Bonus::m_bExcludesKeyword offset");
static_assert(offsetof(CDAC_Modifier_Enigma_Primordial_Bonus, m_eExcludedKeyword) == 0x850, "CDAC_Modifier_Enigma_Primordial_Bonus::m_eExcludedKeyword offset");

// A unit with this keyword counts for every alliance.
static const EUnitKeyword k_eKeywordEveryAlliance = static_cast<EUnitKeyword>(50); // guess: name

// The level of the team's alliance that applies to pUnit, 0 when it does not belong to it.
int CDAC_Modifier_Enigma_Primordial_Bonus::GetBonusLevel(CDAC_NPC* pUnit) {
    int iTeam = GetModifierParent(this)->m_iTeamNum == 2 ? 0 : 1;
    int nLevel = 0;
    for (const DACTeamKeywordState_t& state : g_pDACGameRules->m_vecTeamKeywords[iTeam]) {
        if (state.m_eKeyword == m_eAllianceKeyword) {
            nLevel = state.m_nLevel;
            break;
        }
    }
    if (nLevel == 0)
        return 0;
    if (m_bNeedsKeyword) {
        bool bBelongs = pUnit->GetKeywords().HasElement(static_cast<EUnitKeyword>(m_eNeededKeyword));
        if (!bBelongs)
            bBelongs = pUnit->GetKeywords().HasElement(k_eKeywordEveryAlliance);
        if (!bBelongs)
            return 0;
    }
    if (m_bExcludesKeyword) {
        bool bExcluded = pUnit->GetKeywords().HasElement(static_cast<EUnitKeyword>(m_eExcludedKeyword));
        if (!bExcluded)
            bExcluded = pUnit->GetKeywords().HasElement(k_eKeywordEveryAlliance);
        if (bExcluded)
            return 0;
    }
    return nLevel;
}
