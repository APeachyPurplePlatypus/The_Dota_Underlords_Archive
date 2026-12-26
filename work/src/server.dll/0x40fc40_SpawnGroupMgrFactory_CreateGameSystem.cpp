// src: RTTI - server.dll 0xe356a0, slot 3.
#include "source2/server_spawngroup_mgr.h"

template <typename TBase>
IGameSystem* CGameSystemReallocatingFactory<CSpawnGroupMgrGameSystem, TBase>::CreateGameSystem()
{
    using System = CSpawnGroupMgrGameSystem;
    System* system = static_cast<System*>(g_pMemAlloc->Alloc(sizeof(System)));
    if (system)
        memset(system, 0, sizeof(System));
    ::new (system) System;

    // Slot 35 forwards the complete object address to the factory (0x3f1e10).
    // The shared IGameSystem declaration types that opaque argument as IGameSystem*.
    system->SetGameSystemGlobal(reinterpret_cast<IGameSystem*>(system));
    return system;
}

template IGameSystem* CGameSystemReallocatingFactory<CSpawnGroupMgrGameSystem>::CreateGameSystem();
