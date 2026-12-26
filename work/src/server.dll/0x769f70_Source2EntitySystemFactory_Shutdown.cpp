// src: RTTI - server.dll 0xef0680, factory slot 2. The corresponding client class
// has a different linked list layout, including a different sized delete.
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/gameentitysystem.h"

class CSource2EntitySystem;
// Creation is defined separately (slot 3, server.dll 0x769f10).
template <>
CSource2EntitySystem* CGameSystemReallocatingFactory<CSource2EntitySystem>::CreateGameSystem();
extern CGameEntitySystem* g_pWorldEntitySystem; // 0x12b3880

// src: guess - the auxiliary object at +0x20b8 is detached before slots 1 and 2 run.
class IEntitySystemSession {
public:
    virtual void v00() = 0;
    virtual void Shutdown() = 0;
    virtual void Release() = 0;
};

// src: guess - 0x76d056..0x76d0ac creates and links one node per network class.
// 0x76a030..0x76a04c destroys the CUtlString and deletes the node.
// src: RTTI - ServerClass template argument at 0xef0658. Field names are inferred.
class ServerClass {
public:
    const char* m_pNetworkName;
    ServerClass* m_pNext;
    void* m_pClassInfo;
    void* m_pSerializer;
    void* m_pBaseline;
    void* m_pBinding;
    int m_nClassID;
    int m_nBaselineIndex;
    CUtlString m_Name;
};
static_assert(sizeof(ServerClass) == 0x40, "ServerClass size");

// src: RTTI - server.dll 0xef0658. 0x76ce2c sets the list address and
// 0x76d4ea registers this listener with the entity system.
template <class T>
class CEntity2NetworkClasses : public IEntityListener {
public:
    void OnEntityCreated(CEntityInstance*) override;
    void OnEntitySpawned(CEntityInstance*) override;
    void OnEntityDeleted(CEntityInstance*) override;
    void OnEntityParentChanged(CEntityInstance*, CEntityInstance*) override;

    T** m_ppClasses;
};
extern CEntity2NetworkClasses<ServerClass> g_ServerNetworkClasses; // 0x11f6a90

// src: guess - 0x76a078 clears the entity system, adjacent slot 35 queues spawns
// (0x1f7a9f). Earlier slots are unidentified.
class IEntitySpawnService {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33();
    virtual void SetEntitySystem(CEntitySystem*);
};
extern IEntitySpawnService* g_pEntitySpawnService; // 0x1253d98

// src: guess - 0xb2c9a0 clears CEntitySystem::m_pPostSpawnContext and m_pPostSpawnData.
extern void ClearPostSpawnContext(CEntitySystem* system);

static int FindListener(CUtlVectorEntityListeners<IEntityListener*>& listeners, IEntityListener* listener)
{
    for (int i = 0; i < listeners.Count(); ++i)
        if (listeners[i] == listener)
            return i;
    return -1;
}

// src: guess - release the session and unregister the network class listener.
template <>
void CGameSystemReallocatingFactory<CSource2EntitySystem>::Shutdown()
{
    auto session = static_cast<IEntitySystemSession*>(g_pWorldEntitySystem->m_pListenerAux);
    g_pWorldEntitySystem->m_pListenerAux = nullptr;
    session->Shutdown();
    session->Release();

    auto& listeners = g_pWorldEntitySystem->m_Listeners;
    int index = FindListener(listeners, &g_ServerNetworkClasses);
    if (index != -1) {
        int remaining = listeners.Count() - index - 1;
        if (remaining > 0)
            memmove(&listeners[index], &listeners[index + 1], remaining * sizeof(IEntityListener*));
        --listeners.m_Size;
    }

    ServerClass* current = *g_ServerNetworkClasses.m_ppClasses;
    while (current) {
        ServerClass* next = current->m_pNext;
        delete current;
        current = next;
    }
    auto* spawnService = g_pEntitySpawnService;
    *g_ServerNetworkClasses.m_ppClasses = nullptr;
    spawnService->SetEntitySystem(nullptr);
    ClearPostSpawnContext(g_pWorldEntitySystem);
}
