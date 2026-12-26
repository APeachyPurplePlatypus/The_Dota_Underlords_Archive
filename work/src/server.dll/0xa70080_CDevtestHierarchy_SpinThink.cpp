// CDevtestHierarchy::SpinThink: turns the entity about its rotation axis, once per tick.
// src: RTTI and schema of the class; set as a think function by server.dll:0xa6fba0; public Source SDK mathlib.h
#include "source2/server_devtest.h"
#include "source2/server_curtime.h"
#include "source2/server_entity_think.h"
#include "source2/collision_property_inlines.h"
#include "source2/mathlib_types.h"

void MatrixBuildRotationAboutAxis(const Vector& vAxisOfRot, float angleDegrees, matrix3x4_t& dst); // src: server.dll:0xb8c710
void ConcatTransforms(const matrix3x4_t& in1, const matrix3x4_t& in2, matrix3x4_t& out);            // src: server.dll:0xb8ad30
void MatrixAngles(const matrix3x4_t& matrix, QAngle& angles);                                       // src: server.dll:0xb8c030

// server.dll:0xa70080 (268 B)
void CDevtestHierarchy::SpinThink() {
    matrix3x4_t matRotation;
    MatrixBuildRotationAboutAxis(m_vRotationAxis, m_flRotationSpeed * gpGlobals->m_flTickInterval, matRotation);

    matrix3x4_t matNew;
    ConcatTransforms(EntityToWorldTransform(m_pGameSceneNode), matRotation, matNew);

    Vector vecOrigin(matNew.m_flMatVal[0][3], matNew.m_flMatVal[1][3], matNew.m_flMatVal[2][3]);
    QAngle angles;
    MatrixAngles(matNew, angles);
    m_pGameSceneNode->SetAbsOrigin(vecOrigin);
    m_pGameSceneNode->SetAbsAngles(angles);

    Entity_SetNextThink(this, CurTime() + gpGlobals->m_flTickInterval, ThinkContextToken(0x8fe25404));
}
