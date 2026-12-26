// src: RTTI - client.dll 0x2cf0f0, system vtables 0xd78cb0 and 0xd78b68.
#include "source2/client_spawngroup_mgr.h"

CSpawnGroupMgrGameSystem::CSpawnGroupMgrGameSystem()
{
    m_Groups.SetLessFunc(SpawnGroupHandleLess);
}

// Both RTTI arguments name the complete class. Slot 3 returns the secondary interface.
template <typename TBase>
class CGameSystemReallocatingFactory<CSpawnGroupMgrGameSystem, TBase> {
public:
    virtual bool Init();
    virtual void PostInit();
    virtual void Shutdown();
    virtual IGameSystem* CreateGameSystem();
    virtual void DestroyGameSystem(IGameSystem*);
};

template <typename TBase>
IGameSystem* CGameSystemReallocatingFactory<CSpawnGroupMgrGameSystem, TBase>::CreateGameSystem()
{
    using System = CSpawnGroupMgrGameSystem;
    System* system = static_cast<System*>(g_pMemAlloc->Alloc(sizeof(System)));
    if (system)
        memset(system, 0, sizeof(System));
    ::new (system) System;

    // Slot 35 forwards the complete object address to the factory (0x2b2b60).
    // The shared IGameSystem declaration types that opaque argument as IGameSystem*.
    system->SetGameSystemGlobal(reinterpret_cast<IGameSystem*>(system));
    return system;
}

template IGameSystem* CGameSystemReallocatingFactory<CSpawnGroupMgrGameSystem>::CreateGameSystem();
