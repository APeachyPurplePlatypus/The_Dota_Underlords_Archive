// src: script binding name "DeleteCreatedSpawnGroups" (server.dll:0x4448f0); the data description uses the same code for its input
//      DeleteCreatedSpawnGroups; schema CPointTemplate.
#include "source2/interfaces/ivengineserver2.h"
#include "source2/server_point_template.h"

extern IVEngineServer2* g_pEngineServer; // src: server.dll:0x12545b0

// server.dll:0x906260 (137 B)
void CPointTemplate::ScriptDeleteCreatedSpawnGroups() {
    int nSpawnGroups = m_createdSpawnGroupHandles.m_Size;
    for (int i = 0; i < nSpawnGroups; i++)
        g_pEngineServer->UnloadSpawnGroup(static_cast<const SpawnGroupHandle_t*>(m_createdSpawnGroupHandles.m_Memory.m_pMemory)[i], 0);
    m_createdSpawnGroupHandles.m_Size = 0;
    m_SpawnedEntityHandles.m_Size = 0;
}
