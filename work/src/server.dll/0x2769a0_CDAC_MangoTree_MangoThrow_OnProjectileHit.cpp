// src: RTTI CDAC_MangoTree_MangoThrow (base CDAC_Ability, schema size 0x588);
//      str "fxindex", "preview_fx_index", "modifier_mango", "%f %f %f", "position",
//          "mana_replenish", "health_replenish"
#define GAME_DLL
#include "include/gm1_dac_entity_lookup.h"
#include "source2/dac_npc_modifiers.h"
#include "source2/server_dac_ability_cast.h"
#include "source2/server_dac_ability_projectile_classes.h"
#include "source2/shared_exact_utils_g16.h"
#include "include/dac_ability_owner_handles.h"

// server.dll:0x2769a0 (804 B)
bool CDAC_MangoTree_MangoThrow::OnProjectileHit(const DACProjectileHitInfo_t& info)
{
    if (ToDACNPC(EntityFromHandle(info.m_hTarget)))
        return false;

    g_pDACParticleManager->DestroyParticle(
        ParticleIndex_t(static_cast<KeyValues*>(info.m_pExtraData)->GetInt("fxindex", -1)), false);
    g_pDACParticleManager->DestroyParticle(
        ParticleIndex_t(static_cast<KeyValues*>(info.m_pExtraData)->GetInt("preview_fx_index", -1)), false);

    Vector vPos = info.m_vLocation;
    vPos.z = 0.0f;

    KeyValues kv("modifier_mango");
    kv.SetString("position", SharedVarArgs("%f %f %f", vPos.x, vPos.y, vPos.z));
    kv.SetInt("mana_replenish", GetLevelSpecialValue(m_vecManaReplenish, m_iLevel));
    kv.SetInt("health_replenish", GetLevelSpecialValue(m_vecHealthReplenish, m_iLevel));

    GetOwnerUnit(this)->AddNewModifier(GetAbilityParentEntity(this), nullptr, "modifier_mango", &kv, false);
    return false;
}
