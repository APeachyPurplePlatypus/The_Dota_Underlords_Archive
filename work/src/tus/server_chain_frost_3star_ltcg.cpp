// Chain frost of the three-star Lich. src: RTTI CDAC_Ability_Lich_ChainFrost_3star; str "modifier_lich_chainfrost_slow", "Hero_Lich.ChainFrostImpact.Hero"
// The body of 0x0cb2d0 comes from the included source: the shipped call does not pass its unread parameter.
#include "server_find_units_callers_ltcg.cpp"
#include "source2/dac_npc_modifiers.h"
#include "source2/server_dac_gamerules_w20.h"
#include "source2/shared_exact_utils_g16.h"

// Members as in dac_ability_lists.h (CDAC_Ability_Lich_ChainFrost)
class CDAC_Ability_Lich_ChainFrost_3star : public CDAC_Ability {
public:
    bool OnProjectileHit(const DACProjectileHitInfo_t& info) override;

    int32_t m_SoundEventGuid;            // +0x538
    CUtlVector<int32_t> m_vecJumpRange;  // +0x540
    CUtlVector<int32_t> m_vecJumps;      // +0x558
    CUtlVector<float> m_vecSlowDuration; // +0x570
    CUtlVector<int32_t> m_vecDamage;     // +0x588
    CUtlVector<int32_t> m_vecSlowValue;  // +0x5a0
    int32_t m_iBounces;                  // +0x5b8
};
static_assert(offsetof(CDAC_Ability_Lich_ChainFrost_3star, m_vecSlowValue) == 0x5a0, "m_vecSlowValue");

// server.dll:0xff2e0 (1976 B, vtable slot 255): damages and slows the unit, then sends the frost on to the next one
bool CDAC_Ability_Lich_ChainFrost_3star::OnProjectileHit(const DACProjectileHitInfo_t& info)
{
    CDAC_NPC* pTarget = ToDACNPC(EntityFromHandle(info.m_hTarget));
    Vector vecPosition = info.m_vLocation;
    CUtlVector<CDAC_NPC*> vecTargets;
    CDAC_NPC* pOwner = GetAbilityCaster(this);
    if (pOwner)
        vecTargets = FindUnitsInCellRange(pOwner->m_iTeamNum, vecPosition, GetLevelSpecialValue(m_vecJumpRange, m_iLevel), 2, 0x37, 0x10, FIND_ANY_ORDER);
    vecTargets.FindAndRemove(pTarget);

    if (pTarget) {
        if (!(HasModifierState(pTarget, MODIFIER_STATE_INVULNERABLE) || HasModifierState(pTarget, MODIFIER_STATE_MAGIC_IMMUNE))) {
            KeyValues kv("modifier_lich_chainfrost_slow");
            kv.SetFloat("duration", GetLevelSpecialValue(m_vecSlowDuration, m_iLevel));
            kv.SetInt("slow_value", GetLevelSpecialValue(m_vecSlowValue, m_iLevel));
            pTarget->AddNewModifier(GetAbilityCaster(this), this, "modifier_lich_chainfrost_slow", &kv, false);
            FUN_2b65f0(GetAbilityCaster(this), pTarget, this, GetLevelSpecialValue(m_vecDamage, m_iLevel), 2, 0, 0);
        }
        DACGameRules()->EmitSoundOnUnit(pTarget, true, "Hero_Lich.ChainFrostImpact.Hero", nullptr, false);
    }

    int nJumps = static_cast<KeyValues*>(info.m_pExtraData)->GetInt("jumps");
    if (vecTargets.Count() > 0 && nJumps > 0) {
        CDAC_NPC* pNextTarget = vecTargets[0];
        KeyValues kv("modifier_lich_chain_frost");
        kv.SetPtr("target", pNextTarget);
        kv.SetFloat("delay", 0.2f);
        kv.SetInt("jumps", nJumps - 1);
        kv.SetString("position", SharedVarArgs("%f %f %f", vecPosition.x, vecPosition.y, vecPosition.z));
        CDAC_NPC* pCaster = GetAbilityCaster(this);
        if (pCaster)
            pCaster->AddNewModifier(pCaster, this, "modifier_lich_chain_frost", &kv, false);
    }
    return true;
}
