// src: RTTI (.?AVCTriggerPhysics@@ in server.dll);
//      str ("InputSetLinearForcePointAt" / "SetLinearForcePointAt" in CTriggerPhysics datadesc server.dll:0x9832b0);
//      reuses work/include/source2/server_trigger_physics.h read-only;
//      callees (server.dll:0x3c1fd0, server.dll:0x0b49a0 UpdateWorldSpace, server.dll:0xb8f470 VectorTransform).
// Reconstructed Source 2 server CTriggerPhysics::InputSetLinearForcePointAt (server.dll:0x983b90, 185 B).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_trigger_physics.h"
#include "../../include/source2/mathlib_vecmat.h"

// src: guess - server.dll:0x3c1fd0, extracts a Vector value from a CVariant
void VariantToVector(const CVariant* pValue, Vector* pOut);

// src: public Source SDK CBaseEntity::EntityToWorldTransform; the matrix lives in the scene node
inline const matrix3x4_t& EntityToWorldTransform(CBaseEntity* pEntity) {
    CGameSceneNode* pNode = pEntity->m_pGameSceneNode;
    pNode->UpdateWorldSpace();
    return *reinterpret_cast<const matrix3x4_t*>(pNode->m_mNodeToWorld);
}

// server.dll:0x983b90 (185 B)
void CTriggerPhysics_InputSetLinearForcePointAt(CTriggerPhysics* pSelf, inputdata_t& inputdata) {
    VariantToVector(&inputdata.value, &pSelf->m_vecLinearForcePointAt);
    VectorTransform(&pSelf->m_vecLinearForcePointAt, EntityToWorldTransform(pSelf), &pSelf->m_vecLinearForcePointAtWorld);
    const Vector& vecOrigin = pSelf->m_pGameSceneNode->GetAbsOrigin();
    Vector vecDir;
    vecDir.x = pSelf->m_vecLinearForcePointAtWorld.x - vecOrigin.x;
    vecDir.y = pSelf->m_vecLinearForcePointAtWorld.y - vecOrigin.y;
    vecDir.z = pSelf->m_vecLinearForcePointAtWorld.z - vecOrigin.z;
    pSelf->m_vecLinearForceDirection = vecDir;
}
