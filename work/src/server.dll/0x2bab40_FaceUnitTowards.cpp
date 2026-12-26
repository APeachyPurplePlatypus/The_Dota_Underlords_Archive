// A unit on the board turns towards another one.
// src: public SDK mathlib (VectorAngles with a pseudo up vector, MatrixGetColumn, Vector::NormalizeInPlaceSafe)
#define GAME_DLL
#define SOURCE2_NO_GLOBAL_NEW
#include "include/dac_unit_runtime_states.h"
#include "source2/server_entity_handle_lookup.h"

float VectorNormalize(Vector& vec);                                                // server.dll:0xb8f280
void VectorAngles(const Vector& forward, const Vector& pseudoup, QAngle& angles); // server.dll:0xb8ee50

// The column by value and assigned: the parts are loaded before the first one is stored (server.dll:0x2c6550 too).
static inline Vector MatrixColumn(const float (*pMatrix)[4], int nColumn)
{
    Vector vecColumn;
    vecColumn.x = pMatrix[0][nColumn];
    vecColumn.y = pMatrix[1][nColumn];
    vecColumn.z = pMatrix[2][nColumn];
    return vecColumn;
}

// guess: name. The first column of the node's transform: the direction it looks in.
static inline Vector NodeForward(CGameSceneNode* pNode)
{
    Server_SceneNodeUpdateWorldSpace(pNode);
    Vector vecForward;
    vecForward = MatrixColumn(reinterpret_cast<const float(*)[4]>(pNode->m_mNodeToWorld), 0);
    VectorNormalize(vecForward);
    return vecForward;
}

// src: public SDK vector.h Vector::NormalizeInPlaceSafe
static inline float NormalizeInPlaceSafe(Vector& vec, const Vector& vecFallback)
{
    float flLength = VectorNormalize(vec);
    if (flLength == 0.0f)
        vec = vecFallback;
    return flLength;
}

// server.dll:0x2bab40 (314 B)
void FaceUnitTowards(CDAC_NPC* pUnit, CDAC_NPC* pTarget)
{
    if (!pTarget)
        return;
    const Vector& vecFrom = UnitOrigin(pUnit);
    const Vector& vecTo = UnitOrigin(pTarget);
    Vector vecDirection;
    vecDirection.x = vecTo.x - vecFrom.x;
    vecDirection.y = vecTo.y - vecFrom.y;
    vecDirection.z = vecTo.z - vecFrom.z;
    NormalizeInPlaceSafe(vecDirection, NodeForward(pUnit->m_pGameSceneNode));
    QAngle angFacing;
    VectorAngles(vecDirection, Vector(0.0f, 0.0f, 1.0f), angFacing);
    pUnit->m_pGameSceneNode->SetAbsAngles(angFacing);
}
