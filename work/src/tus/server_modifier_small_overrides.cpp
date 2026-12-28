// src: RTTI of the classes named below; key names and modifier names are strings of the shipped functions.
// Short overrides of ability and modifier classes: value loads and handle lookups only.
#include "../server.dll/include/dac_modifier_events.h"
#include "source2/dac_npc_modifiers.h"
#include "source2/tier1/keyvalues.h"

class CDAC_Modifier_Spectre_SpectralDagger_Buff : public CDAC_Modifier {
public:
    void OnRefresh(KeyValues* pKV) override;

    int32_t m_nBonusMovePct;     // +0x840 str "bonus_move_pct"
    int32_t m_nBonusAttackSpeed; // +0x844 str "bonus_aspd"
    CDAC_NPC* m_pTarget;         // +0x848 str "target"
};

// server.dll:0x30bab0 (141 B, slot 69)
void CDAC_Modifier_Spectre_SpectralDagger_Buff::OnRefresh(KeyValues* pKV)
{
    if (!pKV)
        return;
    m_nBonusMovePct = pKV->GetInt("bonus_move_pct");
    m_nBonusAttackSpeed = pKV->GetInt("bonus_aspd");
    m_pTarget = ToDACNPC(static_cast<CBaseEntity*>(pKV->GetPtr("target")));
    OnIntervalThink();
}

class CDAC_Modifier_Jull_RowArmor : public CDAC_Modifier {
public:
    void OnCreated(KeyValues* pKV) override;

    int32_t m_nArmorPct; // +0x840 str "armor_pct"
};

// server.dll:0x395e60 (152 B, slot 68)
void CDAC_Modifier_Jull_RowArmor::OnCreated(KeyValues* pKV)
{
    m_nArmorPct = pKV->GetInt("armor_pct");
    GetModifierParent(this)->ClearCurrentEnemy();
}

class CDAC_Ability_Hobgen_LetsGoCrazy : public CDAC_Ability {
public:
    bool CheckCastCondition() override;
};

// server.dll:0x38fab0 (154 B, slot 236)
bool CDAC_Ability_Hobgen_LetsGoCrazy::CheckCastCondition()
{
    return !GetAbilityCaster(this)->m_pModifierManager->FindModifierByName("modifier_hobgen_letsgocrazy", nullptr);
}
