// src: RTTI (.?AVCPhysicsHook@@ in server.dll, COL off=0x0);
//      reads entity_common.h read-only.
// Reconstructed Source 2 server CPhysicsHook::InitHookList (server.dll:0x8b0a40, 95 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#include "../../include/source2/server_physics_hook.h"

// server.dll:0x8b0a40 (95 B)
void CPhysicsHook::InitHookList() {
    m_HookMem.EnsureCapacity(4);
}
