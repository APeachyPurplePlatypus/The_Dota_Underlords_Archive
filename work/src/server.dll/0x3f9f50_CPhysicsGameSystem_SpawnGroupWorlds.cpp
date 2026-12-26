// src: RTTI CPhysicsGameSystem (server.dll:0x125e688). guess: all function names
#include "../../include/source2/physics_game_system.h"

// server.dll:0x3f9f50 (319 B)
void CPhysicsGameSystem::NotifySlot119(const uint32_t* pSpawnGroup)
{
    if (pSpawnGroup) {
        CUtlStringToken hSpawnGroup = { *pSpawnGroup };
        PhysicsWorld_t* pGroup = FindSpawnGroupWorld(hSpawnGroup);
        if (pGroup && pGroup->m_pWorld)
            pGroup->m_pWorld->VFunc_119();
    } else {
        for (uint16_t i = 0; i < m_mapSpawnGroupWorlds.MaxElement(); ++i) {
            if (m_mapSpawnGroupWorlds.IsValidIndex(i))
                m_mapSpawnGroupWorlds[i].m_pWorld->VFunc_119();
        }
    }
}

// server.dll:0x3fa090 (319 B)
void CPhysicsGameSystem::NotifySlot120(const uint32_t* pSpawnGroup)
{
    if (pSpawnGroup) {
        CUtlStringToken hSpawnGroup = { *pSpawnGroup };
        PhysicsWorld_t* pGroup = FindSpawnGroupWorld(hSpawnGroup);
        if (pGroup && pGroup->m_pWorld)
            pGroup->m_pWorld->VFunc_120();
    } else {
        for (uint16_t i = 0; i < m_mapSpawnGroupWorlds.MaxElement(); ++i) {
            if (m_mapSpawnGroupWorlds.IsValidIndex(i))
                m_mapSpawnGroupWorlds[i].m_pWorld->VFunc_120();
        }
    }
}

// server.dll:0x3fdf00 (181 B)
void CPhysicsGameSystem::FlushSlot37(void* pArgument)
{
    if (!m_bFlushPending)
        return;
    for (uint16_t i = 0; i < m_mapSpawnGroupWorlds.MaxElement(); ++i) {
        if (m_mapSpawnGroupWorlds.IsValidIndex(i))
            m_mapSpawnGroupWorlds[i].m_pWorld->VFunc_37(pArgument);
    }
    m_bFlushPending = false;
}
