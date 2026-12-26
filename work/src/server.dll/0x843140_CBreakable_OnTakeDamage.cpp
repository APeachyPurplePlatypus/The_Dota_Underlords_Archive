// src: RTTI .?AVCBreakable@@ slot 96; public Source SDK game/server/func_break.cpp CBreakable::OnTakeDamage.
#include "source2/server_breakable.h"
#include "source2/server_entity_handle_lookup.h"
#include "source2/takedamageinfo_ctor_inlines.h"

enum { matUnbreakableGlass = 7 }; // src: public Source SDK func_break.h Materials
enum { DAMAGE_NO = 0, DAMAGE_YES = 2 }; // public Source SDK const.h

// server.dll:0x843140 (462 B)
int CBreakable::OnTakeDamage(const CTakeDamageInfo& info) {
    CTakeDamageInfo subInfo = info;

    // If attacker can't do at least the min required damage to us, don't take any damage from them
    if (m_takedamage == DAMAGE_NO || info.m_flDamage < m_iMinHealthDmg)
        return 0;

    // Check our damage filter
    if (!PassesDamageFilter(subInfo)) {
        m_bTookPhysicsDamage = false;
        return 1;
    }

    if (m_Material == matUnbreakableGlass)
        return 0;

    float flPropDamage = GetBreakableDamage(subInfo, this);
    subInfo.m_flDamage = flPropDamage;

    int iPrevHealth = m_iHealth;
    CBaseEntity::OnTakeDamage(subInfo);

    // In case a output of the health change needs the old value, it is put back before the update
    int iNewHealth = m_iHealth;
    SetHealth(iPrevHealth);
    if (!UpdateHealth(iNewHealth, EntityInstanceFromHandle(g_pEntityList, info.m_hAttacker)))
        return 1;

    // Make a shard noise each time func breakable is hit, if it's capable of taking damage
    if (m_takedamage == DAMAGE_YES) {
        // Don't play shard noise if being burned.
        if ((subInfo.m_bitsDamageType & DMG_BURN) == 0)
            DamageSound();
    }

    return 1;
}
