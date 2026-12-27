#pragma once

#include "tools_resource_listener.h"
#include "client_lightprobe.h"
#include "tier0_threadtools.h"
#include "tier1/utllinkedlist.h"

// src: RTTI CEnvCubemapToolsResourceListener, client.dll:0x2685b0
// src: guess - CBaseCubemap registers the listener and adds itself at client.dll:0x268680.
class CEnvCubemapToolsResourceListener : public IToolsResourceListener {
public:
    void OnResourceChanges(const BodyResourceChange_t* changes, int count) override;

    CThreadMutex m_Mutex;
    uint64_t m_nUnknown38;
    CUtlLinkedList<CBaseCubemap*> m_Cubemaps;
};
static_assert(offsetof(CEnvCubemapToolsResourceListener, m_Cubemaps) == 0x40, "cubemap list offset");
