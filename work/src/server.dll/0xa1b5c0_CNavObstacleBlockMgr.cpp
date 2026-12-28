// src: RTTI (.?AVCNavObstacleBlockMgr@@ in server.dll, COL off=0x0);
//      disasm server.dll:0xa1b5c0 (212 B);
//      reads server_entities.h read-only.
// Reconstructed Source 2 server CNavObstacleBlockMgr method (1 RVA / 212 B):
//   SetObstacleEntity (0xa1b5c0, 212 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define GAME_DLL
#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_nav_obstacle_block_mgr.h"

// server.dll:0xa1b5c0 (212 B)
void CNavObstacleBlockMgr::SetObstacleEntity(uint32_t nObstacleId, CBaseEntity* pEntity) {
    int32_t nIdx = m_ObstacleMap.Find(nObstacleId, NavObstacleBlockHashMap_t::HashKey(nObstacleId));
    if (nIdx != -1) {
        NavObstacleBlock_t& entry = m_ObstacleMap.m_table[nIdx].m_KV.m_Data;
        if (pEntity && pEntity->m_pEntity) {
            CEntityIdentity* pId = pEntity->m_pEntity;
            uint32_t nHandle = pId->m_EHandle;
            int32_t nSerial = static_cast<int32_t>(nHandle >> CBaseHandle::NUM_SERIAL_NUM_SHIFT_BITS) -
                              static_cast<int32_t>(pId->m_flags & 1u);
            uint32_t nEntry = (nHandle == CBaseHandle::INVALID_EHANDLE_INDEX)
                ? CBaseHandle::ENT_ENTRY_MASK
                : (nHandle & CBaseHandle::ENT_ENTRY_MASK);
            entry.m_hEnt = CEntityHandle((static_cast<uint32_t>(nSerial) << CBaseHandle::NUM_SERIAL_NUM_SHIFT_BITS) | nEntry);
        } else {
            entry.m_hEnt = CEntityHandle();
        }
    }
}
