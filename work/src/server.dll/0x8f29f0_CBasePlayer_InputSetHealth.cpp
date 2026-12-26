// src: public Source SDK game/server/player.cpp CBasePlayer::InputSetHealth.
#include <stdlib.h>
#include "source2/server_entity_take_damage.h"
#include "source2/takedamageinfo_inlines.h"
#include "../../src/server.dll/include/networkvar_plain_member.h"

NETWORK_VAR_CHANGER(CBasePlayer, m_ArmorValue)

inline int VariantInt(const CVariant& value)
{
    if (value.m_type == FIELD_FLOAT32)
        return (int)value.m_flValue;
    if (value.m_type == FIELD_FLOAT64)
        return (int)value.m_dValue;
    return value.m_nValue;
}

// server.dll:0x8f29f0 (477 B)
// Purpose: Input handler for setting the player's health
void CBasePlayer::InputSetHealth(inputdata_t& inputdata) {
    int iNewHealth = VariantInt(inputdata.value);
    int iDelta = abs(m_iHealth - iNewHealth);
    if (iNewHealth > m_iHealth) {
        TakeHealth(iDelta, DMG_GENERIC);
    } else if (iNewHealth < m_iHealth) {
        // Strip off and restore armor so that it doesn't absorb any of this damage.
        int armor = m_ArmorValue;
        SetNetworkVar<CBasePlayer_NetworkVar_m_ArmorValue>(m_ArmorValue, 0);
        CTakeDamageInfo info(this, this, iDelta, DMG_GENERIC);
        TakeDamage(info);
        SetNetworkVar<CBasePlayer_NetworkVar_m_ArmorValue>(m_ArmorValue, armor);
    }
}
