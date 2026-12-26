// src: engine/host/host.cpp & engine/host/saverestoredatamgr.cpp (`host.dll:0x1c5080` 83 B, `host.dll:0x1e6030` 59 B)
// Reconstructed Source 2 Translation Unit: CSource2HostAppSystem::Connect & CSaveRestoreDataMgrAppSystem::Connect.
// Canonical recipe: area=game (`14.29.30037`, `--profile valve`, flags=["/Iwork/include"]).

#include "source2/host_appsystem_connect.h"

bool CSaveRestoreDataMgrAppSystem::Connect(HostCreateInterfaceFn factory) { // src: host.dll:0x1e6030 (59 B)
    if (!HostAppSystemDetail::CTier1AppSystemMixin<CSaveRestoreDataMgr>::Connect(factory)) {
        return false;
    }
    ConnectSchemaModuleBase(&factory, 1);
    ++m_nSchemaConnectCount;
    return true;
}

bool CSource2HostAppSystem::Connect(HostCreateInterfaceFn factory) { // src: host.dll:0x1c5080 (83 B)
    if (!HostAppSystemDetail::CSchemaAppSystemMixin<CSource2HostBase>::Connect(factory)) {
        return false;
    }
    ConnectGameInterfacesHost(&factory, 1, 3);
    return true;
}
