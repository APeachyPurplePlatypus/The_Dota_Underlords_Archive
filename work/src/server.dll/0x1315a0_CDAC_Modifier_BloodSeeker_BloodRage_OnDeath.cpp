// src: RTTI CDAC_Modifier_BloodSeeker_BloodRage; str "Hero_Bloodseeker.bloodbath"; class as in
//      0x1313b0_CDAC_Modifier_BloodSeeker_BloodRage_AttackSpeed.cpp
#include "include/dac_modifier_events.h"
#include "include/dac_modifier_handles.h"
#include "include/dac_unit_search.h"
#include "include/gm1_dac_unit_def.h"
#include "source2/server_dac_ability_cast.h"
#include "source2/server_gamemodes.h"

class CDAC_Modifier_BloodSeeker_BloodRage : public CDAC_Modifier {
public:
    int32_t m_nSelfDmgPct;          // +0x840 str "self_dmg_pct"
    int32_t m_nHealPct;             // +0x844 str "heal_pct"
    int32_t m_nAttackSpeedBonusMax; // +0x848 str "attack_speed_bonus_max"
    int32_t m_nMinHealthPct;        // +0x84c str "min_health_pct"
    int32_t m_nRadius;              // +0x850 str "radius"
    bool m_bThinkStarted;           // +0x854 guess: name (set by OnAttackStart, server.dll:0x1312d0)

    CModifierFunctionResult OnDeath(const CModifierParams& params);
};
static_assert(offsetof(CDAC_Modifier_BloodSeeker_BloodRage, m_nRadius) == 0x850, "m_nRadius");

// server.dll:0x1315a0 (1912 B). src: schema enum modifierfunction MODIFIER_EVENT_ON_DEATH: an enemy killed by the unit heals
// it by a share of the victim's maximum health; with three stars any enemy that dies within the radius does
CModifierFunctionResult CDAC_Modifier_BloodSeeker_BloodRage::OnDeath(const CModifierParams& params)
{
    CDAC_NPC* pDead = ToDACNPC(EntityFromHandle(params.hunit));
    bool bCounts = ToDACNPC(EntityFromHandle(params.hattacker)) == GetModifierParent(this);
    if (!bCounts && DACGameRules()->m_pGameMode->AreThreeStarAbilitiesEnabled() && GetModifierParent(this)->m_nRank == 3) {
        DACBoardCell_t cell = WorldToBoardCell(GetModifierParent(this)->m_pGameSceneNode->GetAbsOrigin());
        DACBoardCell_t cellDead = WorldToBoardCell(pDead->m_pGameSceneNode->GetAbsOrigin());
        if (abs(cell.m_nRow - cellDead.m_nRow) <= m_nRadius || abs(cell.m_nColumn - cellDead.m_nColumn) <= m_nRadius)
            bCounts = true;
    }
    if (pDead && bCounts && !HasModifierState(GetModifierParent(this), MODIFIER_STATE_PASSIVES_DISABLED)
        && pDead != GetParentUnit(this) && !pDead->InSameTeam(GetParentUnit(this))) {
        const DACUnitDef* pUnitDef = GetUnitDef(pDead);
        if (pUnitDef && pUnitDef->m_bIncreasesKillCounts) {
            float flMaxHealth = pDead->GetMaxHealth();
            float flHeal = m_nHealPct * flMaxHealth * 0.01f;
            DACGameRules()->EmitSoundOnUnit(GetModifierParent(this), true, "Hero_Bloodseeker.bloodbath", nullptr, false);
            DAC_HealUnit(GetModifierParent(this), flHeal, GetModifierAbility(this), false, true, GetModifierCaster(this));
        }
    }
    return 0.0f;
}
