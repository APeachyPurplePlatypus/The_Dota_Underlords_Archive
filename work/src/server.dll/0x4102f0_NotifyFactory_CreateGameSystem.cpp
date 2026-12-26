// src: RTTI - server.dll:0x4102f0, CNotifyManager factory slot 3.
#include "source2/notify_manager.h"

IGameSystem* CGameSystemReallocatingFactory<CNotifyManager, INotify>::CreateGameSystem()
{
    auto* system = static_cast<CNotifyManager*>(g_pMemAlloc->Alloc(sizeof(CNotifyManager)));
    if (system)
        memset(system, 0, sizeof(CNotifyManager));
    ::new (system) CNotifyManager;
    system->SetGameSystemGlobal(system);
    return system;
}
