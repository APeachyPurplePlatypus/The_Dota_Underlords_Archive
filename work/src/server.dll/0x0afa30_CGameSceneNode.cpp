// src: RTTI CGameSceneNode, server.dll vtable slot 1 (0x0afa30).
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/client_entities.h"

CGameSceneNode::~CGameSceneNode() {
    if (m_pAlignedData) {
        void** aligned = reinterpret_cast<void**>(reinterpret_cast<uintptr_t>(m_pAlignedData) & ~uintptr_t(7));
        g_pMemAlloc->RegionFree(0x37, aligned[-1]);
        m_pAlignedData = nullptr;
    }
}
