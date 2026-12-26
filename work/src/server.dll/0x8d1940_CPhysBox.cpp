// src: RTTI - CPhysBox, server.dll:0x8d1940, slot 29.
// src: guess - reject small hits, failed damage filters and unbreakable glass.
#include "source2/server_phys_box.h"

bool CPhysBox::ShouldIgnoreDamage(const CTakeDamageInfo& info) {
    constexpr int matUnbreakableGlass = 7; // src: schema - Materials

    if (static_cast<unsigned char>(m_pEntity->m_flags >> 9) & 1u)
        return true;

    if (info.m_flDamage < m_iMinHealthDmg)
        return true;

    if (!PassesDamageFilter(info)) {
        m_bTookPhysicsDamage = false;
        return true;
    }

    return m_Material == matUnbreakableGlass;
}
