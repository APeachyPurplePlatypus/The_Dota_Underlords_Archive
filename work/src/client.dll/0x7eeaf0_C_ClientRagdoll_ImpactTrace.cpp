// src: RTTI (.?AVC_ClientRagdoll@@ in client.dll, vtable slot 114: client.dll:0x7eeaf0);
//      public Source SDK C_ClientRagdoll::ImpactTrace; str "ragdoll_impact_strength" (client.dll:0x11672a0).
#include "source2/client_client_ragdoll.h"
#include "source2/client_gamemovement.h"
#include "source2/collision_property_inlines.h"
#include "source2/physics_object_body.h"

extern ConVar ragdoll_impact_strength; // src: client.dll:0x11672a0, str "ragdoll_impact_strength"

enum { DMG_BLAST = (1 << 6) }; // public Source SDK shareddefs.h

// client.dll:0x7eeaf0 (417 B, 4 chunks: 0x7eeaf0 + 0x7eeb20 + 0x7eebf5 + 0x7eec86)
void C_ClientRagdoll::ImpactTrace(CGameTrace* pTrace, int iDamageType, const char* pCustomImpactName) {
    (void)pCustomImpactName;
    IPhysicsObjectBody* pPhysicsObject = reinterpret_cast<IPhysicsObjectBody*>(VPhysicsGetObject(this));
    if (!pPhysicsObject)
        return;
    if (!pPhysicsObject->IsMotionEnabled())
        return;

    Vector dir = pTrace->m_vEndPos - pTrace->m_vStartPos;
    if (iDamageType & DMG_BLAST) {
        dir *= 500.0f;
        pPhysicsObject->ApplyForceCenter(dir);
    } else {
        Vector hitpos;
        VectorMA(pTrace->m_vStartPos, pTrace->m_flFraction, dir, hitpos);
        VectorNormalize(dir);
        dir *= ragdoll_impact_strength.GetFloat();
        pPhysicsObject->ApplyForceOffset(dir, hitpos);
    }
}
