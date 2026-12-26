// src: RTTI (.?AVCLogicNPCCounter@@, .?AVCLogicNPCCounterAABB@@, .?AVCLogicNPCCounterOBB@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_logic_npc_counter.h);
//      reads server_entities.h read-only.
// Reconstructed Source 2 server CLogicNPCCounter hierarchy methods (3 RVAs / 506 B):
//   CLogicNPCCounter::Spawn                (0x87bc70, 152 B)
//   CLogicNPCCounterAABB::Spawn            (0x87c2a0, 198 B)
//   CLogicNPCCounterOBB::IsPointInOuterBox (0x87c830, 156 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#include "../../include/source2/server_logic_npc_counter.h"

// server.dll:0x87bc70 (152 B)
void CLogicNPCCounter::Spawn(CEntityKeyValues* pKV) {
    LogicNPCCounterDetail::BaseEntitySpawn(this, pKV);
    SetThink(&LogicNPCCounterDetail::NPCCounterThinkThunk, 0.0f, nullptr, nullptr);
    float flNow = gpGlobals ? gpGlobals->GetCurTime() : 0.0f;
    SetNextThink(static_cast<float>(static_cast<double>(flNow) + 0.2), nullptr);
    m_bCallChangedInvoked = true;
    m_bMinCountMet = true;
}

// server.dll:0x87c2a0 (198 B)
void CLogicNPCCounterAABB::Spawn(CEntityKeyValues* pKV) {
    CLogicNPCCounter::Spawn(pKV);
    ComputeOuterBounds(&m_vDistanceOuterMins, &m_vDistanceOuterMaxs, &m_vOuterMins, &m_vOuterMaxs);
}

// server.dll:0x87c830 (156 B)
bool CLogicNPCCounterOBB::IsPointInOuterBox(const Vector* pPoint) {
    LogicNPCCounterDetail::CTransformMatrix3x4 matWorld;
    LogicNPCCounterDetail::AngleMatrix(&m_angAngles, &m_vOrigin, &matWorld);
    Vector vLocal;
    LogicNPCCounterDetail::VectorITransform(pPoint, &matWorld, &vLocal);
    if (vLocal.x > m_vOuterMaxs.x || !(vLocal.x >= m_vOuterMins.x)) return false;
    if (vLocal.y > m_vOuterMaxs.y || !(vLocal.y >= m_vOuterMins.y)) return false;
    if (vLocal.z > m_vOuterMaxs.z || !(vLocal.z >= m_vOuterMins.z)) return false;
    return true;
}
