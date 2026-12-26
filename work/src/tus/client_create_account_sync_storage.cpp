// src: client.dll; public SDK gcsdk/sharedobject.h (REG_SHARED_OBJECT_SUBCLASS, CreateSharedObjectSubclass). Area game.
#include "source2/client_dac_account_sync_storage.h"

template <class SharedObjectSubclass_t>
GCSDK::CSharedObject* CreateSharedObjectSubclass() {
    return new SharedObjectSubclass_t;
}

// client.dll:0x662c50. Registered by 0x642fb0 with "Create(CDACAccountSyncStorage)".
template GCSDK::CSharedObject* CreateSharedObjectSubclass<CDACAccountSyncStorage>();
