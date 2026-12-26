// src: RTTI (.?AVCDAC_Item_ArcaneBoots@@ in server.dll:0x224260, 346 B)
//      schema CBaseEntity::m_hOwnerEntity (+0x31c), CDAC_Ability::m_iLevel (+0x488),
//             CDAC_NPC::m_flMana (+0x488), CDAC_NPC::m_flMaxMana (+0x48c), CDAC_NPC::m_nUnitTeam (+0x468)
// Reuses dac_modifier_events.h and CDAC_AbilityLevelArray pattern from server_abilities.h.

#include "dac_modifier_events.h"

template <class T>
struct ArcaneBootsLevelArray_t {
    int32_t m_Size;             // +0x00
    T* m_pElements;             // +0x08
    int32_t m_nAllocationCount; // +0x10
    int32_t m_nGrowSize;        // +0x14

    T GetForLevel(int32_t nLevel) const {
        int32_t nIdx = nLevel - 1;
        if (m_Size == 0) {
            return static_cast<T>(0);
        }
        int32_t nMax = m_Size - 1;
        const int32_t& rIdx = (nIdx >= nMax) ? nMax : nIdx;
        if (rIdx < 0) {
            return m_pElements[0];
        }
        return m_pElements[rIdx];
    }
};

struct CDAC_ArcaneBootsPlayerState {
    uint8_t m_Opaque00[0x207]; // +0x00..+0x207 // RULE-EXCEPTION: filler-member, opaque player state prefix before flag (+0x207)
    bool m_bAutoCast;          // +0x207 (guess name)
};

class IDACPlayerResourceForArcaneBoots {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual CDAC_ArcaneBootsPlayerState* GetPlayer(int32_t nTeamID); // slot 12 (+0x60)
};

extern IDACPlayerResourceForArcaneBoots* g_pArcaneBootsPlayerMgr; // src: server.dll:0x1253d90

class CDAC_Item_ArcaneBoots : public CBaseEntity {
public:
    uint8_t m_Opaque440[0x48];                      // +0x440..+0x488 // RULE-EXCEPTION: filler-member, opaque CDAC_Ability prefix before m_iLevel (+0x488)
    int32_t m_iLevel;                               // +0x488
    uint8_t m_Opaque48C[0x11c];                     // +0x48c..+0x5a8 // RULE-EXCEPTION: filler-member, opaque CDAC_Item prefix before mana pct array (+0x5a8)
    ArcaneBootsLevelArray_t<int32_t> m_vecManaPct;  // +0x5a8

    bool ShouldCastOnMana(); // src: server.dll:0x224260 (guess name)
};
static_assert(offsetof(CDAC_Item_ArcaneBoots, m_iLevel) == 0x488, "m_iLevel");
static_assert(offsetof(CDAC_Item_ArcaneBoots, m_vecManaPct) == 0x5a8, "m_vecManaPct");

// server.dll:0x224260 (346 B)
bool CDAC_Item_ArcaneBoots::ShouldCastOnMana() {
    int32_t nThresholdPct = m_vecManaPct.GetForLevel(m_iLevel);
    CDAC_NPC* pCaster = ToDACNPC(GameEntityFromHandle(m_hOwnerEntity));
    int32_t nManaPct = static_cast<int32_t>((pCaster->m_flMana * 100.0f) / pCaster->m_flMaxMana);
    if (nManaPct >= nThresholdPct) {
        return true;
    }
    CDAC_NPC* pOwner = ToDACNPC(GameEntityFromHandle(m_hOwnerEntity));
    if (g_pGameRules) {
        CDAC_ArcaneBootsPlayerState* pPlayer = g_pArcaneBootsPlayerMgr->GetPlayer(pOwner->m_nUnitID);
        if (pPlayer && pPlayer->m_bAutoCast) {
            return true;
        }
    }
    return false;
}
