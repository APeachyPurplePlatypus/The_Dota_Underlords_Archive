// The impact of Spirit Breaker's charge. src: RTTI CDAC_Ability_SpiritBreaker_ChargeOfDarkness (vtable server.dll:0xdf42e8, slot 255); schema of the class;
// particle, sound, modifier and key names
// The shipped calls do not pass the unread parameters of the unit filter (0x0ca640) and of SetParticleControlEnt (0x725f60): both bodies are in this link.
#include "server_unit_search_ltcg.cpp"
#include "server_particle_control_ent_body_ltcg.cpp"
#include "source2/dac_npc_modifiers.h"
#include "source2/mathlib/vector_inlines.h"
#include "source2/server_dac_ability_cast.h"
#include "source2/dac_ability_lists.h"
#include "source2/dac_pathfinder.h"
#include "../server.dll/include/dac_ability_move_parent.h"
#include "../server.dll/include/dac_board_grid.h"
#include "../server.dll/include/h4_dac_board_cell.h"

const float k_flBounceSeconds = 1.0f; // guess: name; the target flies to its new cell, the stun starts when it lands

// server.dll:0x2faa40 (2,274 B): the charge hits its target, which is thrown to the closest free cell and stunned there
bool CDAC_Ability_SpiritBreaker_ChargeOfDarkness::OnProjectileHit(const DACProjectileHitInfo_t& info)
{
    if (m_bFinished || static_cast<KeyValues*>(info.m_pExtraData)->GetInt("id") != m_iCurProjectileIndex)
        return true;
    FinishCharge();

    CDAC_NPC* pTarget = ToDACNPC(EntityFromHandle(info.m_hTarget));
    if (pTarget && FUN_0ca640(pTarget, 2, 0x37, 0, GetAbilityCaster(this)->m_iTeamNum) == 0) {
        if (pTarget == m_pTarget) {
            DACGameRules()->EmitSoundOnUnit(pTarget, true, "Hero_Spirit_Breaker.Charge.Impact", nullptr, false);
            CDAC_PathfindingCell* pLandingCell = nullptr;
            for (int nRange = 1; nRange < CDAC_Pathfinder::GridSize + 1 && !pLandingCell; ++nRange) {
                DACCellSearchOptions_t options;
                pLandingCell = g_DACPathfinder.FindOpenCell(UnitOrigin(pTarget), nRange, options);
            }
            DACBoardCell_t targetCell = WorldToBoardCell(UnitOrigin(pTarget));
            CDAC_PathfindingCell* pTargetCell = g_DACPathfinder.GetCell(DACBoardPosition_t(targetCell.m_nRow, targetCell.m_nColumn));
            FUN_2b65f0(GetAbilityCaster(this), pTarget, this, (float)GetLevelSpecialValue(m_vecDamage, m_iLevel), 2, 0, 0);

            if (pLandingCell && pTargetCell) {
                ReserveCellForUnit(pTarget, BoardPositionToWorld(pLandingCell->m_Position), k_flBounceSeconds);
                CDAC_NPC* pCaster = GetAbilityCaster(this);
                if (pTarget == EntityFromHandle(pTargetCell->m_hUnit)) {
                    pTargetCell->m_hUnit = CHandle<CDAC_NPC>();
                    pTargetCell->Reserve(pCaster, -1.0f);
                }

                KeyValues kv("modifier_spirit_breaker_charge_of_darkness_target_bounce");
                kv.SetFloat("x", BoardPositionToWorld(pLandingCell->m_Position).x);
                kv.SetFloat("y", BoardPositionToWorld(pLandingCell->m_Position).y);
                kv.SetFloat("leap_duration", k_flBounceSeconds);
                kv.SetFloat("stun_duration", GetLevelSpecialValue(m_vecStunDuration, m_iLevel) - k_flBounceSeconds);
                pTarget->AddNewModifier(GetAbilityCaster(this), this, "modifier_spirit_breaker_charge_of_darkness_target_bounce", &kv, false);
            }

            ParticleIndex_t nFXIndex = GameParticleManager()->CreateParticle("particles/units/heroes/hero_spirit_breaker/spirit_breaker_greater_bash.vpcf", 2, pTarget);
            GameParticleManager()->SetParticleControlEnt(nFXIndex, 0, pTarget, 5, "attach_hitloc", UnitOrigin(pTarget));
            GameParticleManager()->SetParticleControlEnt(nFXIndex, 1, GetAbilityMoveParent(this), 1, nullptr, vec3_invalid);
            GameParticleManager()->ReleaseParticleIndex(nFXIndex);
            DACGameRules()->EmitSoundOnUnit(pTarget, true, "Hero_Spirit_Breaker.GreaterBash", nullptr, false);
        }
        m_bFinished = true;
    }
    return false;
}
