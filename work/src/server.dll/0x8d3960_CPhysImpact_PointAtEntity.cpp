// src: public Source SDK game/server/physimpact.cpp CPhysImpact::PointAtEntity; util.cpp UTIL_PointAtNamedEntity, UTIL_PointAtEntity.
#define GAME_DLL
#include "source2/server_entity_name_search.h"
#include "include/w143_phys_impact.h"
#include "source2/mathlib/vector_inlines.h"

extern "C" __declspec(dllimport) void DevMsg(int nLevel, const char* pMsg, ...); // src: imp:tier0.dll!DevMsg
const char* Server_EntityIdentityGetName(CEntityIdentity* pIdent);              // src: server.dll:0xb155d0
void VectorAngles(const Vector& forward, QAngle& angles);                       // src: server.dll:0xb8f050

inline const char* GetDebugName(CBaseEntity* pEntity) { return Server_EntityIdentityGetName(pEntity->m_pEntity); }
inline const char* GetClassname(CBaseEntity* pEntity) {
    const char* pszName = pEntity->m_pEntity->m_designerName;
    return pszName ? pszName : "";
}

// Purpose: Orients the first entity towards the second
inline bool UTIL_PointAtEntity(CBaseEntity* pEnt, CBaseEntity* pTargetEnt) {
    if (pTargetEnt == nullptr || pEnt == nullptr)
        return false;

    Vector dir = pTargetEnt->m_pGameSceneNode->GetAbsOrigin() - pEnt->m_pGameSceneNode->GetAbsOrigin();
    VectorNormalize(dir);

    // Point at the desired angles
    QAngle angle;
    VectorAngles(dir, angle);
    pEnt->SetLocalAngles(angle);
    pEnt->m_pGameSceneNode->SetAbsAngles(angle);
    return true;
}

inline void UTIL_PointAtNamedEntity(CBaseEntity* pEnt, CUtlSymbolLarge strTarget) {
    // Attempt to find the entity
    if (!UTIL_PointAtEntity(pEnt, FindEntityByName(nullptr, strTarget, pEnt))) {
        DevMsg(1, "%s (%s) was unable to point at an entity named: %s\n", GetClassname(pEnt), GetDebugName(pEnt), strTarget.String());
    }
}

// server.dll:0x8d3960 (356 B)
void CPhysImpact::PointAtEntity() {
    // If we're not targetted at anything, don't bother
    if (!m_directionEntityName.m_pString)
        return;

    UTIL_PointAtNamedEntity(this, m_directionEntityName);
}
