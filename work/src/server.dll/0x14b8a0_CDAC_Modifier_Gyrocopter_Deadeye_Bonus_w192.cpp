// src: RTTI CDAC_Modifier_Gyrocopter_Deadeye_Bonus (CDAC_Modifier vtable slot 68, +0x220, OnCreated(KeyValues*));
//      str "pierce_damage_pct".
// Recipe: game area, 14.29.30037 valve /d2OptimizeMagicStatics- /fp:fast.

#include "include/w174_dac_entity_lookup.h"

class CDAC_Modifier_Gyrocopter_Deadeye_Bonus : public CDAC_Modifier {
public:
    void OnCreated(KeyValues* pKV); // vtable slot 68 (+0x220)

    int32_t m_nRulesEntryID;     // +0x840 guess: slot 95 (0x14aa50) finds the game-rules entry (0x28-byte records) with this id; 4 on create
    bool m_bPrimaryEnabled;      // +0x844 guess: slot 95 tests it before using m_nPrimaryValue; set on create
    int32_t m_nPrimaryValue;     // +0x848 guess: slot 95 passes it with the entry to FUN_2be1a0; 4 on create
    bool m_bSecondaryEnabled;    // +0x84c guess: slot 95 tests it before using m_nSecondaryValue; not set on create
    int32_t m_nSecondaryValue;   // +0x850 guess: second branch of slot 95, same use as m_nPrimaryValue
    int32_t m_nSlot94Value;      // +0x854 guess: slot 94 (0x14a900) passes it to FUN_ca640; not set on create
    int32_t m_nPierceDamagePct;  // +0x858 ("pierce_damage_pct")
};
static_assert(offsetof(CDAC_Modifier_Gyrocopter_Deadeye_Bonus, m_nPrimaryValue) == 0x848, "m_nPrimaryValue");
static_assert(offsetof(CDAC_Modifier_Gyrocopter_Deadeye_Bonus, m_nPierceDamagePct) == 0x858, "m_nPierceDamagePct");

void CDAC_Modifier_Gyrocopter_Deadeye_Bonus::OnCreated(KeyValues* pKV)
{
    m_nRulesEntryID = 4;
    m_bPrimaryEnabled = true;
    m_nPrimaryValue = 4;
    m_nPierceDamagePct = pKV->GetInt("pierce_damage_pct", 0);
}
