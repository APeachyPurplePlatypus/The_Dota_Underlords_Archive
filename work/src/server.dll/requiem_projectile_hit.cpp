// src: RTTI and str Hero_Nevermore.RequiemOfSouls.Damage; slot 255.
#include "source2/server_dac_ability_requiem.h"
using namespace DACRequiemDetail;

bool CDAC_Ability_ShadowFiend_Requiem::OnProjectileHit(const DACProjectileHitInfo_t& info)
{
    CDAC_NPC* pTarget = ToDACNPC(EntityFromHandle(info.m_hTarget));
    if (pTarget)
    {
        float flDamage = (float)GetLevelSpecialValue(m_vecDamage, m_iLevel);
        DACJullHappyHourDetail::ApplyModifierDamage(GetAbilityCaster(this), pTarget, this, flDamage, 2, 0, 0);
        DACGameRules()->EmitSoundOnUnit(pTarget, true, "Hero_Nevermore.RequiemOfSouls.Damage", nullptr, false);
    }
    return false;
}
