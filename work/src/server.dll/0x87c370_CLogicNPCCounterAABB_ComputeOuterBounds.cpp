// src: RTTI .?AVCLogicNPCCounterAABB@@ slot 213 (CSoundOpvarSetAABBEntity has the same code in slot 214); public Source SDK
//      game/server/baseentity.h (EntityToWorldSpace), public/mathlib/vector.h (VectorMin, VectorMax).
#define GAME_DLL
#include "source2/server_logic_npc_counter.h"
#include "source2/server_entity_space.h"
#include "source2/mathlib_vecmat.h"

// server.dll:0x87c370 (445 B)
void CLogicNPCCounterAABB::ComputeOuterBounds(Vector* pDistMins, Vector* pDistMaxs, Vector* pOuterMins, Vector* pOuterMaxs) {
    Vector vecWorldMins, vecWorldMaxs;
    EntityToWorldSpace(this, *pDistMins, &vecWorldMins);
    EntityToWorldSpace(this, *pDistMaxs, &vecWorldMaxs);
    VectorMin(vecWorldMins, vecWorldMaxs, *pOuterMins);
    VectorMax(vecWorldMins, vecWorldMaxs, *pOuterMaxs);
}
