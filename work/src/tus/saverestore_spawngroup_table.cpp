// src: RTTI CSpawnGroupCompletionCallbackGameSystem (server.dll:0x742540 / client.dll:0x701710, 7ch 349 B x2 = 14 rows).
#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE

#include "include/saverestore_spawngroup_table.h"

int CSpawnGroupCompletionCallbackOps::FindOrAddGroup(uint32_t hSpawnGroup) {
    int nCount = m_vecGroups.m_Size;
    int i = 0;
    for (; i < nCount; ++i) {
        if (m_vecGroups.m_Memory.m_pMemory[i].m_hSpawnGroup == hSpawnGroup)
            break;
    }
    if (nCount == i) {
        i = m_vecGroups.AddToTail();
        m_vecGroups.m_Memory.m_pMemory[i].m_hSpawnGroup = hSpawnGroup;
        m_vecGroups.m_Memory.m_pMemory[i].m_nCallbackCount = 0;
    }
    return i;
}
