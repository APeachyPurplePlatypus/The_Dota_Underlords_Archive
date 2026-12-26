#pragma once
// src: host.dll:0x1c5080 (CSource2HostBase::Connect, 83 B), host.dll:0x1e6030 (CSaveRestoreDataMgr::Connect, 59 B)
// Standalone Source 2 host AppSystem Connect extension header (inherits frozen host_systems.h classes read-only).

#include "host_systems.h"

void ConnectTier1LibrariesHost(HostCreateInterfaceFn* pFactoryList, int nFactoryCount);            // src: host.dll:0x2a38a0
void ConnectGameInterfacesHost(HostCreateInterfaceFn* pFactoryList, int nFactoryCount, int nType); // src: host.dll:0x27b770

namespace HostAppSystemDetail {

template <class Base>
class CTier1AppSystemMixin : public Base {
public:
    bool Connect(HostCreateInterfaceFn factory) {
        ConnectTier1LibrariesHost(&factory, 1);
        return true;
    }
};

template <class Base>
class CSchemaAppSystemMixin : public CTier1AppSystemMixin<Base> {
public:
    bool Connect(HostCreateInterfaceFn factory) {
        if (!CTier1AppSystemMixin<Base>::Connect(factory)) {
            return false;
        }
        ConnectSchemaModuleBase(&factory, 1);
        ++this->m_nSchemaConnectCount;
        return true;
    }
};

} // namespace HostAppSystemDetail

class CSaveRestoreDataMgrAppSystem : public HostAppSystemDetail::CTier1AppSystemMixin<CSaveRestoreDataMgr> {
public:
    bool Connect(HostCreateInterfaceFn factory); // src: host.dll:0x1e6030 (59 B)
};

class CSource2HostAppSystem : public HostAppSystemDetail::CSchemaAppSystemMixin<CSource2HostBase> {
public:
    bool Connect(HostCreateInterfaceFn factory); // src: host.dll:0x1c5080 (83 B)
};
