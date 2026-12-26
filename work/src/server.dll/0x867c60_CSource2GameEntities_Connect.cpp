// src: RTTI (.?AVCSource2GameEntities@@, IAppSystem::Connect slot 0, server.dll:0x867c60, 82 B);
//      inherits CGameAppSystem<ISource2GameEntities> -> CTier3AppSystem -> CTier2AppSystem -> CTier1AppSystem
//      (cf. work/include/source2/appframework/tier_app_systems.h and host.dll:0x1c5080 / client.dll:0x6a9410).

#include "source2/server_gameinterface.h"

// Models inherited CTier1AppSystem::Connect(CreateInterfaceFn factory) without editing shared server_gameinterface.h.
static bool ConnectTier1AppSystem(CreateInterfaceFn factory)
{
    ConnectTier1Libraries(&factory, 1);
    return true;
}

// Models inherited CTier2AppSystem::Connect(CreateInterfaceFn factory) without editing shared server_gameinterface.h.
static bool ConnectSchemaAppSystem(CSource2GameEntities* pSelf, CreateInterfaceFn factory)
{
    if (!ConnectTier1AppSystem(factory))
        return false;
    ConnectSchemaModuleBase(&factory, 1);
    ++pSelf->m_nConnectRefCount;
    return true;
}

// server.dll:0x867c60 (82 B, IAppSystem slot 0)
bool CSource2GameEntities::Connect(CreateInterfaceFn factory)
{
    if (!ConnectSchemaAppSystem(this, factory))
        return false;
    ConnectTier3Libraries(&factory, 1, 1);
    return true;
}
