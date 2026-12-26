// src: RTTI - CPushable, server.dll:0x843310, slot 29.
// src: guess - reject small hits, failed damage filters and unbreakable glass.
#include "source2/server_pushable.h"

bool CPushable::ShouldIgnoreDamage(const CTakeDamageInfo& info) {
    constexpr int matUnbreakableGlass = 7; // src: schema - Materials

    if (info.m_flDamage < m_iMinHealthDmg)
        return true;

    if (!PassesDamageFilter(info)) {
        m_bTookPhysicsDamage = false;
        return true;
    }

    if (m_Material == matUnbreakableGlass)
        return true;

    return false;
}
