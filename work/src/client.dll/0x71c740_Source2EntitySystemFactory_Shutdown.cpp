// src: RTTI - client.dll 0xe4fea8, factory slot 2.
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/gameentitysystem.h"

class CSource2EntitySystem;
// Creation is defined separately in factory slot 3.
template <>
CSource2EntitySystem* CGameSystemReallocatingFactory<CSource2EntitySystem>::CreateGameSystem();
extern CGameEntitySystem* g_pClientEntitySystem; // 0x118d6b0

// src: guess - the auxiliary object at +0x20b8 is detached before slots 1 and 2 run.
class IEntitySystemSession {
public:
    virtual void v00() = 0;
    virtual void Shutdown() = 0;
    virtual void Release() = 0;
};

// src: RTTI - ClientClass template argument at 0xe4fe80.
// src: guess - 0x71f8b0..0x71f937 allocates and links the client nodes.
// The intermediate pointers are initialized together and their roles are unknown.
class ClientClass {
public:
    const char* m_pNetworkName;
    const char* m_pClassName;
    ClientClass* m_pNext;
    void* m_pClassData[6];
    int m_nClassID;
    int m_nBaselineIndex;
    CUtlString m_Name;
    bool m_bRegistered;
};
static_assert(sizeof(ClientClass) == 0x60, "ClientClass size");

// src: RTTI - client.dll 0xe4fe80. 0x71f5e4 sets the list address and
// 0x71fb2e registers this listener with the entity system.
template <class T>
class CEntity2NetworkClasses : public IEntityListener {
public:
    void OnEntityCreated(CEntityInstance*) override;
    void OnEntitySpawned(CEntityInstance*) override;
    void OnEntityDeleted(CEntityInstance*) override;
    void OnEntityParentChanged(CEntityInstance*, CEntityInstance*) override;

    T** m_ppClasses;
};
extern CEntity2NetworkClasses<ClientClass> g_ClientNetworkClasses; // 0x10b2fd8

// src: guess - slot 34 clears the entity system at 0x71c848, as on the server.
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
extern IEntitySpawnService* g_pEntitySpawnService; // 0x111b618

// src: guess - 0xa5a7e0 corresponds to the server post-spawn cleanup.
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
    auto session = static_cast<IEntitySystemSession*>(g_pClientEntitySystem->m_pListenerAux);
    g_pClientEntitySystem->m_pListenerAux = nullptr;
    session->Shutdown();
    session->Release();

    auto& listeners = g_pClientEntitySystem->m_Listeners;
    int index = FindListener(listeners, &g_ClientNetworkClasses);
    if (index != -1) {
        int remaining = listeners.Count() - index - 1;
        if (remaining > 0)
            memmove(&listeners[index], &listeners[index + 1], remaining * sizeof(IEntityListener*));
        --listeners.m_Size;
    }

    ClientClass* current = *g_ClientNetworkClasses.m_ppClasses;
    while (current) {
        ClientClass* next = current->m_pNext;
        delete current;
        current = next;
    }
    auto* spawnService = g_pEntitySpawnService;
    *g_ClientNetworkClasses.m_ppClasses = nullptr;
    spawnService->SetEntitySystem(nullptr);
    ClearPostSpawnContext(g_pClientEntitySystem);
}
