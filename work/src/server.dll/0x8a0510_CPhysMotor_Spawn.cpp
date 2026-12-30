// src: RTTI (.?AVCPhysMotor@@ in server.dll:0x8a0510, 518 B);
//      public Source SDK 2013 game/server/physconstraint.cpp (CPhysMotor::Spawn);
//      str ("Warning! Can't specify mins/maxs for point entities! (%s)\n" @ 0xe13248,
//           "Phys_motor %s does not have a valid axis helper, and self-destructed!\n" @ 0xf54c50);
//      imp (tier0.dll!Warning);
//      schema (work/schemas/server.dll.json via work/include/source2/server_phys_motor.h).
#include <math.h>
#include "source2/server_phys_motor.h"
#include "source2/server_point_entity_spawn.h"
#include "source2/mathlib/vector_inlines.h"

// server.dll:0x8a0510 (518 B)
void CPhysMotor::Spawn(const CEntityKeyValues* pKeyValues) {
    CEntityKeyValues* pEditableKeyValues = const_cast<CEntityKeyValues*>(pKeyValues);
    if (pEditableKeyValues->HasKey(BOUNDS_KEY_1)) {
        const char* pszClassname = m_pEntity->m_designerName;
        Warning("Warning! Can't specify mins/maxs for point entities! (%s)\n", pszClassname ? pszClassname : "");
        EntityKeyValues_RemoveKey(pEditableKeyValues, BOUNDS_KEY_1);
    }
    if (pEditableKeyValues->HasKey(BOUNDS_KEY_2)) {
        const char* pszClassname = m_pEntity->m_designerName;
        Warning("Warning! Can't specify mins/maxs for point entities! (%s)\n", pszClassname ? pszClassname : "");
        EntityKeyValues_RemoveKey(pEditableKeyValues, BOUNDS_KEY_2);
    }
    CBaseEntity::Spawn(pKeyValues);

    Vector& axis = m_motor.m_axis;
    axis -= m_pGameSceneNode->m_vecOrigin.m_vecValue;
    if (VectorNormalize(axis) > 1.0f) {
        for (int i = 0; i < 3; ++i) {
            if (fabsf(axis[i]) > 0.998f) {
                if (axis[i] < 0.0f)
                    axis[i] = -1.0f;
                else
                    axis[i] = 1.0f;
                axis[(i + 1) % 3] = 0.0f;
                axis[(i + 2) % 3] = 0.0f;
                break;
            }
        }
    } else {
        Warning("Phys_motor %s does not have a valid axis helper, and self-destructed!\n", Server_PhysMotorIdentityDebugName(m_pEntity));
        m_motor.m_speed = 0.0f;
        SetNextThink(-1.0f, CUtlStringToken(0));
        Server_RemoveEntity(g_pGameEntitySystem, this);
    }
}
