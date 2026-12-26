#pragma once
// src: RTTI class hierarchies of the host.dll app systems (all bases at offset 0, single inheritance):
//        CSaveRestoreDataMgr (vtable 0x33e990) -> CTier3AppSystem<ISaveRestoreDataMgr,0> -> CTier2AppSystem -> CTier1AppSystem
//          -> CTier0AppSystem<I> -> CBaseAppSystem<I> -> ISaveRestoreDataMgr -> IAppSystem
//        CGameModelInfoServer (0x33d830), CGameModelInfoClient (0x33d730): CGameModelInfo -> CTier3AppSystem<IGameModelInfo,0> -> ...
//        CDebugDrawQueueMgr (0x33d618), CHostUtils (0x33dea0), CGameSystem2HostHook (0x33da48):
//          CGameAppSystem<I,0> -> CTier3AppSystem<I,0> -> ...
//      Class names and shape as in the public tier0/tier1/tier2/tier3 app system headers (CTierNAppSystem templates).
// Not co-includable with game_configuration.h (reduced declarations of the same templates).

#include "iappsystem.h"
#include "../tier1/utlvector.h"

class CSchemaRegistration;

template <class IInterface>
class CBaseAppSystem : public IInterface {
public:
    virtual bool Connect(CreateInterfaceFn factory);
    virtual void Disconnect();
    virtual void* QueryInterface(const char* pInterfaceName);
    virtual int Init();
    virtual void Shutdown();
    virtual void PreShutdown();
    virtual const AppSystemInfo_t* GetDependencies();
    virtual int GetTier();
    virtual void Reconnect(CreateInterfaceFn factory, const char* pInterfaceName);
    virtual bool IsSingleton();
    virtual int GetBuildType();
};

template <class IInterface>
class CTier0AppSystem : public CBaseAppSystem<IInterface> {};

// Members read by Disconnect host.dll:0x1c5040 / 0x1e5fb0 (UnregisterSchemaEntries(base, count), then one
// DisconnectSchemaModule per counted connection) and by every destructor (vector at +0x08, no other teardown).
template <class IInterface, int ConVarFlag = 0>
class CTier1AppSystem : public CTier0AppSystem<IInterface> {
protected:
    CUtlVector<CSchemaRegistration*> m_vecSchemaRegistrations; // +0x08, guess: name
    int m_nSchemaConnectCount = 0;                             // +0x20, guess: name (as in host_systems.h)
};

template <class IInterface, int ConVarFlag = 0>
class CTier2AppSystem : public CTier1AppSystem<IInterface, ConVarFlag> {};

template <class IInterface, int ConVarFlag = 0>
class CTier3AppSystem : public CTier2AppSystem<IInterface, ConVarFlag> {};

template <class IInterface, int ConVarFlag = 0>
class CGameAppSystem : public CTier3AppSystem<IInterface, ConVarFlag> {};
