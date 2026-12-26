// src: RTTI .?AVCParticleSystemQuery@@ (client.dll vtable 0xe92620); public Source SDK (Alien Swarm) game/client/particlemgr.cpp /
//      public/particles/particles.h IParticleSystemQuery.
#define SOURCE2_NO_GLOBAL_NEW
#include "include/w193_entity_lookup.h"
#include "../../include/source2/client_particlequery.h"

extern Vector vec3_origin; // src: client.dll:0x111d0b0
// guess: name. A control point keeps the handle of its entity as a 64-bit number.
static inline C_BaseEntity* EntityFromControlPointObject(uint64_t nObject) {
    C_BaseEntity* pEntity = nullptr;
    if (nObject) {
        pEntity = EntityFromHandle(CBaseHandle(static_cast<uint32_t>(nObject)));
    }
    return pEntity;
}

// guess: name; expanded in all functions with a control point
static inline C_BaseEntity* GetControlPointEntity(IPsqParticleCollection* pParticles, int nControlPointNumber) {
    if (nControlPointNumber < 0 || !pParticles->HasControlPointObject(nControlPointNumber)) {
        return nullptr;
    }
    return EntityFromControlPointObject(pParticles->GetControlPointObject(nControlPointNumber));
}

// client.dll:0x86daa0 (403 B)
void CParticleSystemQuery::GetControllingObjectOBBox(IPsqParticleCollection* pParticles, int nControlPointNumber, Vector* pMins, Vector* pMaxs) {
    *pMins = *pMaxs = vec3_origin;
    C_BaseEntity* pEntity = GetControlPointEntity(pParticles, nControlPointNumber);
    if (pEntity) {
        *pMins = !pEntity->GetCollisionProp() ? pEntity->m_pGameSceneNode->GetAbsOrigin() : pEntity->GetCollisionProp()->OBBMins();
        *pMaxs = !pEntity->GetCollisionProp() ? pEntity->m_pGameSceneNode->GetAbsOrigin() : pEntity->GetCollisionProp()->OBBMaxs();
    }
}
