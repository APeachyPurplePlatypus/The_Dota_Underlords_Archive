// src: RTTI CDAC_Modifier_JullPassive (CDAC_Modifier vtable slot 53, +0x1a8); str "jull_talent_03", "armor_pct";
//      schema CDAC_Talent (+0x58 m_pTalentKV in server_dac_talent.h).
// Slot 53 fills a KeyValues with the modifier's display values: with Jull's third talent the talent's
// "armor_pct" is written into it. FUN_2bfec0 (talent lookup) is declared in w192_dac_kv_modifier.h.
// Recipe: game area, 14.29.30037 valve /d2OptimizeMagicStatics- /fp:fast.

#include "include/w192_dac_kv_modifier.h"
#include "../../include/source2/server_dac_talent.h"

// tier1 KeyValues::SetInt(const char*, int) at server.dll:0xbe8010; declared free because the KeyValues class of
// w174_dac_entity_lookup.h declares only GetInt/GetFloat.
void FUN_be8010(KeyValues* pKV, const char* pszKeyName, int nValue);

// ---- CDAC_Modifier_JullPassive (server.dll:0x394c00, 164 B) ----
class CDAC_Modifier_JullPassive : public CDAC_Modifier {
public:
    void FUN_394c00(KeyValues* pKV); // vtable slot 53 (+0x1a8)

    float m_flTickAmount;             // +0x840 ("tick_amount")
    float m_flHypePerSurroundingUnit; // +0x844 ("hype_per_surrounding_unit")
    float m_flTalentCritProc;         // +0x848 guess: the attack handler 0x395770 (registered by slot 75) clears it and sets
                                      //        1.0 when the jull_talent_02 crit ("crit_chance", "crit_bonus_pct") procs
    int32_t m_nArmorPerEnemy;         // +0x84c ("armor_per_enemy")
};

void CDAC_Modifier_JullPassive::FUN_394c00(KeyValues* pKV)
{
    CDAC_Talent* pTalent = FUN_2bfec0(GetModifierCaster(this), "jull_talent_03");
    if (pTalent)
        FUN_be8010(pKV, "armor_pct", pTalent->m_pTalentKV->GetInt("armor_pct", 0));
}
