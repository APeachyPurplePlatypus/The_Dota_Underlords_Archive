// src: host/saverestore_datamgr.cpp (`host.dll:0x1e5fb0`, `0x1e5ff0` — CSaveRestoreDataMgr)
// Reconstructed Source 2 Translation Unit: host/saverestore_datamgr.cpp
// Canonical recipe: area=engine (`14.29.30037`, `--profile valve`, zero extra flags).

#include "../../include/source2/host_systems.h"

void CSaveRestoreDataMgr::Disconnect() { // src: host.dll:0x1e5fb0 (56B)
    UnregisterSchemaEntriesHost(m_vecEntries.m_Memory.m_pMemory, m_vecEntries.m_Size);
    while (m_nSchemaConnectCount > 0) {
        DisconnectSchemaModuleHost();
        --m_nSchemaConnectCount;
    }
    DisconnectTier1Libraries();
}

void CSaveRestoreDataMgr::Reconnect(HostCreateInterfaceFn factory, const char* pszInterfaceName) { // src: host.dll:0x1e5ff0 (51B)
    ReconnectInterfacesHost(factory, pszInterfaceName);
    ConnectSchemaModuleBase(&factory, 1);
    ++m_nSchemaConnectCount;
}
