// src: RTTI CDACServerGCSystem (vtable server.dll:0xde7308 slot 42); public SDK gcsdk/sharedobject.h (REG_SHARED_OBJECT_SUBCLASS)
#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "../../include/source2/server_gcsystem.h"
#include "../../include/source2/gcsdk_shared_object_cache.h"
#include "../../include/source2/econ_item.h"

class CDACLobby;
class CDACServerStaticLobby;
class CDACServerDynamicLobby;

template <class SharedObjectSubclass_t>
GCSDK::CSharedObject* CreateSharedObjectSubclass(); // server.dll:0x375ac0, 0x375ba0, 0x375bf0

#define REG_SHARED_OBJECT_SUBCLASS(_type, _class)                                                               \
    GCSDK::CSharedObject::RegisterFactory(_type, CreateSharedObjectSubclass<_class>, 0, #_class,                \
                                          "BuildCacheSubscribed(" #_class ")", "Create(" #_class ")", "Update(" #_class ")")

// guess: names
enum {
    k_nLobbyTypeID = 0x65,
    k_nServerDynamicLobbyTypeID = 0x66,
    k_nServerStaticLobbyTypeID = 0x69,
};
enum {
    k_unAppIDServerA = 0xfa122,
    k_unAppIDServerB = 0xfa136,
};

// server.dll:0x31c190 (289 B)
void CDACServerGCSystem::PreInitGCClient() {
    if (g_pEngineServerGC->GetAppID() == k_unAppIDServerB || g_pEngineServerGC->GetAppID() == k_unAppIDServerA) {
        if (!g_bDACGameAssertListenerRegistered) {
            RegisterAssertionFailureListener(&g_DACGameAssertListener);
            g_bDACGameAssertListenerRegistered = true;
        }
    }
    REG_SHARED_OBJECT_SUBCLASS(k_nLobbyTypeID, CDACLobby);
    REG_SHARED_OBJECT_SUBCLASS(k_nServerStaticLobbyTypeID, CDACServerStaticLobby);
    REG_SHARED_OBJECT_SUBCLASS(k_nServerDynamicLobbyTypeID, CDACServerDynamicLobby);
    m_GCClient.SetClientVersion(0, true);
}
