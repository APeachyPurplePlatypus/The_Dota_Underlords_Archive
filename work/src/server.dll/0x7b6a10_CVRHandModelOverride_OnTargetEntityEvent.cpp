// src: RTTI (.?AVCVRHandModelOverride@@ in server.dll:0x7b6a10, 249 B, 3ch);
//      guess - OnTargetEntityEvent: applies delta transform from a teleported target entity to this override.
// Canonical recipe: area=game (`14.29.30148`, `--profile valve`, `/Ob3 /d2OptimizeMagicStatics- /fp:fast /volatileMetadata-`).

#include "source2/server_vr_hand_attachment.h"
#include "source2/collision_property_inlines.h"
#include "source2/mathlib_types.h"

extern void AngleMatrix(const QAngle& angles, const Vector& position, matrix3x4_t& matrix);     // src: server.dll:0xb889b0
extern void MatrixInvertOrthonormal(const matrix3x4_t& in, matrix3x4_t& out);                 // src: server.dll:0xb8c8c0; guess: name
extern void ConcatTransforms(const matrix3x4_t& in1, const matrix3x4_t& in2, matrix3x4_t& out); // src: server.dll:0xb8ad30
extern void MatrixAngles(const matrix3x4_t& matrix, QAngle& angles);                          // src: server.dll:0xb8c030

// server.dll:0x7b6a10 (249 B, 3ch)
void CVRHandModelOverride::OnTargetEntityEvent(CBaseEntity* pOther, int nEvent, const VRTeleportEventData_t* pEventData) {
    if (nEvent != 0)
        return;

    const matrix3x4_t& matOtherToWorld = EntityToWorldTransform(pOther->m_pGameSceneNode);

    matrix3x4_t matOldOtherToWorld;
    AngleMatrix(pEventData->m_pOldTransform->m_angAngles, pEventData->m_pOldTransform->m_vecOrigin, matOldOtherToWorld);

    matrix3x4_t matWorldToOldOther;
    MatrixInvertOrthonormal(matOldOtherToWorld, matWorldToOldOther);

    matrix3x4_t matDelta;
    ConcatTransforms(matOtherToWorld, matWorldToOldOther, matDelta);

    const matrix3x4_t& matThisToWorld = EntityToWorldTransform(m_pGameSceneNode);

    matrix3x4_t matNewThisToWorld;
    ConcatTransforms(matDelta, matThisToWorld, matNewThisToWorld);

    Vector vecNewOrigin;
    QAngle angNewAngles;
    vecNewOrigin.x = matNewThisToWorld.m_flMatVal[0][3];
    vecNewOrigin.y = matNewThisToWorld.m_flMatVal[1][3];
    vecNewOrigin.z = matNewThisToWorld.m_flMatVal[2][3];
    MatrixAngles(matNewThisToWorld, angNewAngles);

    Teleport(&vecNewOrigin, &angNewAngles, nullptr);
}
