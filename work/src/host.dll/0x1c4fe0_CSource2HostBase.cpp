// src: host/source2hostbase.cpp (`host.dll:0x1c4fe0`, `0x1eda20` — CSource2HostBase)
// Reconstructed Source 2 Translation Unit: host/source2hostbase.cpp
// Canonical recipe: area=engine (`14.29.30037`, `--profile valve`, zero extra flags).

#include "../../include/source2/host_systems.h"

void CSource2HostBase::Reconnect(HostCreateInterfaceFn factory, const char* pInterfaceName) { // src: host.dll:0x1c4fe0 (90B)
    {
        HostCreateInterfaceFn localFactory = factory;
        ReconnectInterfacesHost(factory, pInterfaceName);
        ConnectSchemaModuleBase(&localFactory, 1);
        ++m_nSchemaConnectCount;
    }
    ReconnectGameInterfaceHost(factory, pInterfaceName, 3);
}

int CSource2HostBase::Init() { // src: host.dll:0x1eda20 (58B)
    if (g_pConfigValueRegistryHost) {
        HookUpConfigValuesHost();
    }
    if (g_pCVarHost) {
        ConVar_RegisterHost(0, nullptr);
    }
    RegisterGameInterfacesA();
    RegisterGameInterfacesB();
    return 1;
}
