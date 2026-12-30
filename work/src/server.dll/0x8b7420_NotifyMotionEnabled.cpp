// src: guess - CRagdollProp::InputEnableMotion and DisableMotion pass the entity's
// data object 6 and a true/false flag (server.dll:0x8c75ea and 0x8c7558).
#include "source2/server_phys_hinge.h"

// src: server.dll:0x8b7150 CWatcherList::BuildWatcherList caps the result at 1024.
class CWatcherList {
public:
    int BuildWatcherList(IWatcherCallback** __restrict pOutputList);
    unsigned short m_list;
};

void NotifyMotionEnabled(CWatcherList* pListeners, CBaseEntity* pEntity, bool bEnabled) {
    IWatcherCallback* watchers[1024];
    const int count = pListeners->BuildWatcherList(watchers);
    for (int i = 0; i < count; ++i) {
        IVPhysicsWatcher* watcher = static_cast<IVPhysicsWatcher*>(watchers[i]);
        if (watcher)
            watcher->OnHingePhysicsUpdate(pEntity, bEnabled);
    }
}
