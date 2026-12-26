// src: RTTI CDAC_Modifier_Hobgen_AirStrike (CDAC_Modifier vtable slot 68, +0x220, OnCreated(KeyValues*));
//      str "damage", "strikes", "range", "delay", "fire_duration", "hobgen_precision_strikes_talent".
// Each strike lands on a random cell: row in [m_nStrikeRowMin, m_nStrikeRowMax], column in [range, 7 - range]
// (think, slot 67 chain 0x392a50: RandomInt for both, cell = column + 8 * row). The rows start as [range, 7 - range];
// with the precision strikes talent they are cut to one half of the board by team (team 3: rows up to 3, the
// other team: rows from 4). The strikes start after a randomised fraction of the delay.
// Recipe: game area, 14.29.30037 valve /d2OptimizeMagicStatics- /fp:fast.

#include "include/w192_dac_kv_modifier.h"

// ---- CDAC_Modifier_Hobgen_AirStrike (server.dll:0x392890, 448 B) ----
class CDAC_Modifier_Hobgen_AirStrike : public CDAC_Modifier {
public:
    void OnCreated(KeyValues* pKV); // vtable slot 68 (+0x220)

    int32_t m_nDamage;         // +0x840 ("damage")
    int32_t m_nStrikes;        // +0x844 ("strikes")
    int32_t m_nRange;          // +0x848 ("range")
    float m_flFireDuration;    // +0x84c ("fire_duration")
    float m_flDelay;           // +0x850 ("delay")
    int32_t m_nStrikeRowMin;   // +0x854 guess: lower bound of RandomInt for the struck row (think 0x392a50 chain)
    int32_t m_nStrikeRowMax;   // +0x858 guess: upper bound of RandomInt for the struck row (think 0x392a50 chain)
};
static_assert(offsetof(CDAC_Modifier_Hobgen_AirStrike, m_flFireDuration) == 0x84c, "m_flFireDuration");
static_assert(offsetof(CDAC_Modifier_Hobgen_AirStrike, m_flDelay) == 0x850, "m_flDelay");
static_assert(offsetof(CDAC_Modifier_Hobgen_AirStrike, m_nStrikeRowMax) == 0x858, "m_nStrikeRowMax");

void CDAC_Modifier_Hobgen_AirStrike::OnCreated(KeyValues* pKV)
{
    m_nDamage = pKV->GetInt("damage", 0);
    m_nStrikes = pKV->GetInt("strikes", 0);
    m_nRange = pKV->GetInt("range", 0);
    m_flDelay = pKV->GetFloat("delay", 0.0f);
    m_flFireDuration = pKV->GetFloat("fire_duration", 0.0f);
    m_nStrikeRowMin = m_nRange;
    m_nStrikeRowMax = 7 - m_nRange;
    if (FUN_2bfec0(GetModifierCaster(this), "hobgen_precision_strikes_talent")) {
        if (GetModifierParent(this)->m_iTeamNum == 3)
            m_nStrikeRowMax = 3;
        else
            m_nStrikeRowMin = 4;
    }
    m_flThinkInterval = RandomFloat(0.8f, 1.2f) * m_flDelay;
    m_flThinkTimeAccumulator = 0.0f;
}
