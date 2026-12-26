// src: server.dll DAC Modifiers Wave 5 (2 non-LTCG funcs = 348 B):
//      0x142740 CDAC_Modifier_Legion_Commander_Duel_AllyForceAttack::OnIntervalThink (185 B, slot 67)
//      0x27e240 CDAC_Modifier_OrbOfVenom_Dot::OnCreated (163 B, slot 68)
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include /Iwork/protos/gen /Iwork/src/server.dll/include
#define GAME_DLL
#include "../server.dll/include/dac_modifier_events.h"
#include "source2/dac_npc_modifiers.h"
#include "source2/server_dac_ability_cast.h"

// ---- 1. server.dll:0x142740 (185 B) ----
class CDAC_Modifier_Legion_Commander_Duel_AllyForceAttack : public CDAC_Modifier {
public:
    void OnIntervalThink() override; // src: server.dll:0x142740 (185 B)
};

void CDAC_Modifier_Legion_Commander_Duel_AllyForceAttack::OnIntervalThink()
{
    CDAC_NPC* pTarget = GetForceAttackTarget();
    if (!pTarget || !pTarget->IsAlive() || HasModifierState(pTarget, MODIFIER_STATE_UNTARGETABLE) ||
        !GetModifierCaster(this)->IsAlive()) {
        FUN_2a2d00(this, false);
    }
}

// ---- 2. server.dll:0x27e240 (163 B) ----
class CDAC_Modifier_OrbOfVenom_Dot : public CDAC_Modifier {
public:
    void OnCreated(KeyValues* pKV) override; // src: server.dll:0x27e240 (163 B)

    int32_t m_nDotDamage;      // +0x840 str "dot_damage"
    int32_t m_nDefensiveWound; // +0x844 str "defensive_wound"
    int32_t m_nDefensiveSlow;  // +0x848 str "defensive_aspdslow"
};
static_assert(offsetof(CDAC_Modifier_OrbOfVenom_Dot, m_nDefensiveSlow) == 0x848, "m_nDefensiveSlow");

void CDAC_Modifier_OrbOfVenom_Dot::OnCreated(KeyValues* pKV)
{
    m_nDotDamage = pKV->GetInt("dot_damage", 0);
    m_nDefensiveWound = pKV->GetInt("defensive_wound", 0);
    m_nDefensiveSlow = pKV->GetInt("defensive_aspdslow", 0);
    if (HasSupportGem()) {
        m_flThinkInterval = 0.1f;
        m_flThinkTimeAccumulator = 0.0f;
    } else {
        m_flThinkInterval = 1.0f;
        m_flThinkTimeAccumulator = 0.0f;
    }
    OnIntervalThink();
}
