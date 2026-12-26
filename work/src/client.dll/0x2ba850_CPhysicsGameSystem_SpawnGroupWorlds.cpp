// src: class CPhysicsGameSystem (instance pointer client.dll:0x1131fc8). guess: all function names
// The client copy of work/src/server.dll/0x3f9f50_CPhysicsGameSystem_SpawnGroupWorlds.cpp (the class has 0x18 more bytes in front of the world map: CLIENT_DLL).
#define CLIENT_DLL
#include "../../include/source2/physics_game_system.h"

// client.dll:0x2ba850 (337 B)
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

// client.dll:0x2ba9b0 (337 B)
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

// client.dll:0x2becd0 (184 B)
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
