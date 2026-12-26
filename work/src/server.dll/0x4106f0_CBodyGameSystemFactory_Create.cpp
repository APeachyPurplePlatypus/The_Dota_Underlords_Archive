// src: RTTI (CGameSystemReallocatingFactory<CBodyGameSystem, CBodyGameSystem>, CBodyGameSystem : IGameSystem, IToolsResourceListener), server.dll:0x4106f0 (135 B)
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <new>
#include "source2/tier0_memalloc.h"
#include "source2/tier1_containers.h"

class IGameSystem {
public:
    virtual bool Init() = 0;
    virtual void PostInit() = 0;
    virtual void Shutdown() = 0;
    virtual void GameInit() = 0;
    virtual void GameShutdown() = 0;
    virtual void GameActivate() = 0;
    virtual void GameDeactivate() = 0;
    virtual void ClientFullySignedOn() = 0;
    virtual void Disconnect() = 0;
    virtual void BuildGameSessionManifest() = 0;
    virtual void GameFrameBoundary() = 0;
    virtual void OutOfGameFrameBoundary() = 0;
    virtual void SaveGame() = 0;
    virtual void RestoreGame() = 0;
    virtual void v14() = 0; virtual void v15() = 0; virtual void v16() = 0; virtual void v17() = 0;
    virtual void v18() = 0; virtual void v19() = 0; virtual void v20() = 0; virtual void v21() = 0;
    virtual void v22() = 0; virtual void v23() = 0; virtual void v24() = 0; virtual void v25() = 0;
    virtual void v26() = 0; virtual void v27() = 0; virtual void v28() = 0; virtual void v29() = 0;
    virtual void v30() = 0; virtual void v31() = 0; virtual void v32() = 0; virtual void v33() = 0;
    virtual void v34() = 0;
    virtual void SetGameSystemGlobal(IGameSystem* pSystem) = 0;
    virtual void v36() = 0; virtual void v37() = 0;
    virtual ~IGameSystem() {}

    const char* m_pName;
};
static_assert(sizeof(IGameSystem) == 0x10, "IGameSystem size");

class IToolsResourceListener {
public:
    virtual ~IToolsResourceListener() {}
};

class CBodyGameSystem : public IGameSystem, public IToolsResourceListener {
public:
    CBodyGameSystem() : m_nCounter(0) {}

    bool Init() override;
    void PostInit() override;
    void Shutdown() override;
    void GameInit() override;
    void GameShutdown() override;
    void GameActivate() override;
    void GameDeactivate() override;
    void ClientFullySignedOn() override;
    void Disconnect() override;
    void BuildGameSessionManifest() override;
    void GameFrameBoundary() override;
    void OutOfGameFrameBoundary() override;
    void SaveGame() override;
    void RestoreGame() override;
    void v14() override; void v15() override; void v16() override; void v17() override;
    void v18() override; void v19() override; void v20() override; void v21() override;
    void v22() override; void v23() override; void v24() override; void v25() override;
    void v26() override; void v27() override; void v28() override; void v29() override;
    void v30() override; void v31() override; void v32() override; void v33() override;
    void v34() override;
    void SetGameSystemGlobal(IGameSystem* pSystem) override;
    void v36() override; void v37() override;

    void* m_pReserved18;
    CUtlVector<void*> m_vecBodies;
    CUtlVector<void*> m_vecPending;
    int32_t m_nCounter;
};
static_assert(offsetof(CBodyGameSystem, m_vecBodies) == 0x20, "CBodyGameSystem::m_vecBodies");
static_assert(sizeof(CBodyGameSystem) == 0x58, "CBodyGameSystem size");

#include "source2/gamesystem_factory.h"

template <typename T, typename TBase>
inline TBase* CGameSystemReallocatingFactory<T, TBase>::CreateGameSystem()
{
    T* pSystem = static_cast<T*>(g_pMemAlloc->Alloc(sizeof(T)));
    if (pSystem) {
        memset(pSystem, 0, sizeof(T));
    }
    ::new (pSystem) T;
    pSystem->SetGameSystemGlobal(pSystem);
    return pSystem;
}

template <typename T, typename TBase>
inline void CGameSystemReallocatingFactory<T, TBase>::DestroyGameSystem(IGameSystem* pSystem)
{
    pSystem->SetGameSystemGlobal(nullptr);
    pSystem->~IGameSystem();
    g_pMemAlloc->Free(pSystem);
}

template class CGameSystemReallocatingFactory<CBodyGameSystem, CBodyGameSystem>;
