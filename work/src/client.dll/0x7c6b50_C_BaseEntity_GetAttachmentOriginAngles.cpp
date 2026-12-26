// FUN_7c6b50: C_BaseEntity::GetAttachment(AttachmentHandle_t, Vector& origin, QAngle& angles)
// src: RTTI .?AVC_BaseEntity@@ (client.dll); sits between C_BaseEntity vtable slot 64 (0x7c6a10) and
//      slot 66 (0x7c6c30, the matrix GetAttachment it calls through +0x210); Source SDK body
//      (c_baseentity.cpp: attachment matrix -> MatrixAngles, else the entity's abs origin/angles).
// The member is not declared in the frozen client_entities.h, so it is written as a free function
// taking the entity explicitly (same code on x64). Vector/QAngle in that header have no operator=,
// so the Source member-wise copies are spelled out.
// Recipe: game area, 14.29.30037 valve /d2OptimizeMagicStatics- /fp:fast.
#define SOURCE2_NO_GLOBAL_NEW
#include "include/w178_attachment_math.h"

bool C_BaseEntity::GetAttachment(uint8_t nAttachment, Vector& origin, QAngle& angles)
{
    matrix3x4_t attachmentToWorld;
    if (GetAttachment(nAttachment, &attachmentToWorld)) {
        MatrixAngles(attachmentToWorld, angles, origin);
        return true;
    }

    const Vector& vecAbsOrigin = m_pGameSceneNode->GetAbsOrigin();
    origin.x = vecAbsOrigin.x;
    origin.y = vecAbsOrigin.y;
    origin.z = vecAbsOrigin.z;
    const QAngle& angAbs = m_pGameSceneNode->GetAbsAngles();
    angles.x = angAbs.x;
    angles.y = angAbs.y;
    angles.z = angAbs.z;
    return false;
}
