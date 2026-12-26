// src: RTTI (.?AVCPhysicsGameSystem@@ in server.dll);
//      str (`"SV"`, `"%s:  CPhysicsGameSystem::GameDeactivate\n"`);
//      imp:tier0.dll!LoggingSystem_IsChannelEnabled, imp:tier0.dll!LoggingSystem_Log;
//      schema (work/schemas/server.dll.json via work/include/source2/server_physics.h)
// Reconstructed Source 2 server CPhysicsGameSystem method:
//   GameDeactivate (0x3f7cf0, 132 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_physics.h"

static inline void UnregisterPhysicsDeactivateCallback(CPhysicsGameSystem* pSys) {
    CPhysicsCallbackDesc desc;
    desc.m_pfnCallback = &Server_PhysicsDeactivateThunk;
    desc.m_pContext = pSys->GetCallbackContext();
    g_pPhysicsResourceRegistrar->UnregisterCallback(&desc);
}

// server.dll:0x3f7cf0 (132 B)
void CPhysicsGameSystem::GameDeactivate() {
    if (LoggingSystem_IsChannelEnabled(LOG_PHYSICS_SYS, LS_MESSAGE)) {
        LoggingSystem_Log(LOG_PHYSICS_SYS, LS_MESSAGE, "%s:  CPhysicsGameSystem::GameDeactivate\n", "SV");
    }
    UnregisterPhysicsDeactivateCallback(this);
    GetWorldEntry(0, 0)->m_pWorld->SetActive(false);
}
