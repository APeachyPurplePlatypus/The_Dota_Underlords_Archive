// src: RTTI (.?AVCTriggerPush@@ in server.dll);
//      str ("InputSetPushDirection" / "SetPushDirection" in CTriggerPush datadesc server.dll:0x979740);
//      callees (server.dll:0x3c1fd0, server.dll:0xb88db0 AngleVectors, server.dll:0x0b49a0 UpdateWorldSpace, server.dll:0xb8f150 VectorIRotate).
// Reconstructed Source 2 server CTriggerPush::InputSetPushDirection (server.dll:0x97a420, 134 B).

#include "include/w142_trigger_push.h"
#include "source2/mathlib_vecmat.h"

// src: guess - server.dll:0x3c1fd0, extracts a Vector value from a CVariant
void VariantToVector(const CVariant* pValue, Vector* pOut);

// src: public Source SDK CBaseEntity::EntityToWorldTransform; the matrix lives in the scene node
inline const matrix3x4_t& EntityToWorldTransform(CBaseEntity* pEntity) {
    CGameSceneNode* pNode = pEntity->m_pGameSceneNode;
    pNode->UpdateWorldSpace();
    return *reinterpret_cast<const matrix3x4_t*>(pNode->m_mNodeToWorld);
}

// server.dll:0x97a420 (134 B)
void CTriggerPush::InputSetPushDirection(inputdata_t& inputdata) {
    VariantToVector(&inputdata.value, &m_vecPushDir);

    Vector vecAbsDir;
    QAngle angPushDir = { m_vecPushDir.x, m_vecPushDir.y, m_vecPushDir.z };
    AngleVectors(angPushDir, &vecAbsDir, nullptr, nullptr);

    VectorIRotate(&vecAbsDir, EntityToWorldTransform(this), &m_vecPushDir);
}
