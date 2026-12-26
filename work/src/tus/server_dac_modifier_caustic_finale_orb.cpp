// src: RTTI CDOTA_Modifier_SandKing_CausticFinaleOrb, vtable slot 68 of server.dll:0xcb0e00; the strings of the function.
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#define SOURCE2_ENTITY_MATH_TYPES_DEFINED
#include "../server.dll/include/dac_modifier_events.h"
#include "source2/dac_ability_data.h"
#include "source2/dac_game_manager.h"
#include "source2/dac_kv3_special_loaders.h"
#include "source2/server_dac_modifier_caustic_finale_orb.h"
#include "source2/server_dac_particlemgr.h"
#include "source2/tier1/keyvalues.h"

// guess: name. The entry of a per-level list, clamped to the last one; zero for an empty list.
inline float GetValueAtLevel(const CUtlVector<float>& vecValues, int32_t nLevel)
{
    if (vecValues.Count() == 0)
        return 0.0f;
    nLevel = (nLevel < vecValues.Count() - 1) ? nLevel : (vecValues.Count() - 1);
    if (nLevel < 0)
        return vecValues[0];
    return vecValues[nLevel];
}

// server.dll:0x136d20 (714 B)
void CDOTA_Modifier_SandKing_CausticFinaleOrb::OnCreated(KeyValues* pKV)
{
    m_nAbilityLevel = pKV->GetInt("ability_level", 0);
    const char* pszAbilityName = pKV->GetString("ability_name", "");
    const DAC_AbilityData_t* pAbility = g_pDACGameManager->FindAbilityDefinitionByName(pszAbilityName);
    if (pAbility) {
        LoadKV3IntVector(m_vecRadiusCell, pAbility->m_pKVData->FindMemberStatic(0x1b4aebb0u, "radius_cell"));
        LoadKV3IntVector(m_vecDamageAoe, pAbility->m_pKVData->FindMemberStatic(0xd5bf97bau, "damage_aoe"));
        LoadKV3IntVector(m_vecDamageExpired, pAbility->m_pKVData->FindMemberStatic(0xba4e8846u, "damage_expired"));
        LoadKV3IntVector(m_vecAttackSlow, pAbility->m_pKVData->FindMemberStatic(0xa1ccf70fu, "attack_slow"));
        LoadKV3FloatVector(m_vecSlowDuration, pAbility->m_pKVData->FindMemberStatic(0x5bb20df7u, "slow_duration"));
        LoadKV3FloatVector(m_vecApplyDuration, pAbility->m_pKVData->FindMemberStatic(0x421c4a5eu, "apply_duration"));
    }
    m_flThinkInterval = GetValueAtLevel(m_vecApplyDuration, m_nAbilityLevel);
    m_flThinkTimeAccumulator = 0.0f;
    CDAC_ParticleManager* pParticles = g_pDACParticleManager;
    pParticles->ReleaseParticleIndex(pParticles->CreateParticle(
        CDACParticleCreateInfo("particles/units/heroes/hero_sandking/sandking_caustic_finale_debuff.vpcf", 0, GetModifierParent(this))));
}
