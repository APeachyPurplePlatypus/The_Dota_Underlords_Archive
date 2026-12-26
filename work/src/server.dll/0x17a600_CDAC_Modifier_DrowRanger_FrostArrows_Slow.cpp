// src: RTTI CDAC_Modifier_DrowRanger_FrostArrows_Slow + schema CDAC_Modifier (0x840)
// server.dll RVA 0x17a600 (75 bytes) — reads the two KV stat fields of the
// FrostArrows slow modifier into its member slots at +0x840 / +0x844.

#include "../../include/source2/dac_modifier.h"

extern "C" int __fastcall GetModifierKVInt(void* kv, const char* key, int defaultValue);

class CDAC_Modifier_DrowRanger_FrostArrows_Slow : public CDAC_Modifier {
public:
    void ParseKeyValues(void* kv);

    int m_nMoveSpeedLoss;   // +0x840
    int m_nAttackSpeedLoss; // +0x844
};
static_assert(offsetof(CDAC_Modifier_DrowRanger_FrostArrows_Slow, m_nMoveSpeedLoss) == 0x840, "m_nMoveSpeedLoss offset");
static_assert(offsetof(CDAC_Modifier_DrowRanger_FrostArrows_Slow, m_nAttackSpeedLoss) == 0x844, "m_nAttackSpeedLoss offset");

void CDAC_Modifier_DrowRanger_FrostArrows_Slow::ParseKeyValues(void* kv)
{
    m_nMoveSpeedLoss = GetModifierKVInt(kv, "move_speed_loss", 0);
    m_nAttackSpeedLoss = GetModifierKVInt(kv, "attack_speed_loss", 0);
}
