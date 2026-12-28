// src: public Source SDK game/server/baseentity.cpp CBaseEntity::TraceAttack; schema CBaseModelEntity (m_nAddDecal, m_vDecalPosition,
//      m_vDecalForwardAxis). The clients draw the mark of the hit when the counter changes.
#define GAME_DLL
#include "source2/networkvar.h"
#include "source2/networkvar_plain_member.h"
#include "source2/takedamageinfo.h"

NETWORK_VAR_CHANGER(CBaseModelEntity, m_nAddDecal)
NETWORK_VAR_CHANGER(CBaseModelEntity, m_vDecalPosition)
NETWORK_VAR_CHANGER(CBaseModelEntity, m_vDecalForwardAxis)

void AddMultiDamage(const CTakeDamageInfo& info, CBaseEntity* pEntity); // src: server.dll:0x96b170, public Source SDK takedamageinfo.h

// server.dll:0x7040e0 (353 B)
bool CBaseModelEntity::TraceAttack(const CTakeDamageInfo& info, const Vector& vecDir, CGameTrace* ptr) {
    SetNetworkVar<CBaseModelEntity_NetworkVar_m_nAddDecal>(m_nAddDecal, m_nAddDecal + 1);
    SetNetworkVar<CBaseModelEntity_NetworkVar_m_vDecalPosition>(m_vDecalPosition, info.m_vecDamagePosition);
    SetNetworkVar<CBaseModelEntity_NetworkVar_m_vDecalForwardAxis>(m_vDecalForwardAxis, vecDir);

    if (m_takedamage) {
        AddMultiDamage(info, this);
        return true;
    }
    return false;
}
