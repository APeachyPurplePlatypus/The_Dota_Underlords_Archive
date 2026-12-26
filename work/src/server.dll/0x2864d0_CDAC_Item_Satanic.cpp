// src: RTTI (.?AVCDAC_Item_Satanic@@ in server.dll:0x2864d0, 265 B)
//      schema CDAC_NPC::m_iHealth (+0x200), CBaseEntity::m_hOwnerEntity (+0x31c), CDAC_Ability::m_iLevel (+0x488)
// Reuses dac_modifier_events.h (GetAbilityCaster) and CDAC_AbilityLevelArray pattern from server_abilities.h.

#include "dac_modifier_events.h"

template <class T>
struct SatanicLevelArray_t {
    int32_t m_Size;            // +0x00
    T* m_pElements;            // +0x08
    int32_t m_nAllocationCount;// +0x10
    int32_t m_nGrowSize;       // +0x14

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

class CDAC_Item_Satanic : public CBaseEntity {
public:
    uint8_t m_Opaque440[0x48];                // +0x440..+0x488 // RULE-EXCEPTION: filler-member, opaque CDAC_Ability prefix before m_iLevel (+0x488)
    int32_t m_iLevel;                         // +0x488
    uint8_t m_Opaque48C[0xec];                // +0x48c..+0x578 // RULE-EXCEPTION: filler-member, opaque CDAC_Item prefix before threshold array (+0x578)
    SatanicLevelArray_t<int32_t> m_vecHPThresholdPct; // +0x578

    bool ShouldCastOnLowHealth(); // src: server.dll:0x2864d0 (guess name)
};
static_assert(offsetof(CDAC_Item_Satanic, m_iLevel) == 0x488, "m_iLevel");
static_assert(offsetof(CDAC_Item_Satanic, m_vecHPThresholdPct) == 0x578, "m_vecHPThresholdPct");

// server.dll:0x2864d0 (265 B)
bool CDAC_Item_Satanic::ShouldCastOnLowHealth() {
    CDAC_NPC* pCaster = ToDACNPC(GameEntityFromHandle(m_hOwnerEntity));
    int32_t nMaxHP = pCaster->GetMaxHealth();
    if (nMaxHP < 1) {
        nMaxHP = 1;
    }
    int32_t nThresholdPct = m_vecHPThresholdPct.GetForLevel(m_iLevel);
    return static_cast<int32_t>((static_cast<int64_t>(pCaster->m_iHealth) * 100LL) / nMaxHP) < nThresholdPct;
}
