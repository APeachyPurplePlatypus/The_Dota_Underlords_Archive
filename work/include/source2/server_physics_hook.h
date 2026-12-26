#pragma once
// src: RTTI (.?AVCPhysicsHook@@ in server.dll, COL off=0x0);
//      reads entity_common.h read-only.
// Standalone Source 2 server CPhysicsHook header.

#include <stddef.h>
#include <stdint.h>

#define SOURCE2_NO_GLOBAL_NEW
#include "entity_common.h"

namespace PhysicsHookDetail {

void* UtlMemoryRealloc(void* pOldMem, bool bFreeOld, size_t nNewBytes, size_t nOldBytes); // src: server.dll:0xbdc610

struct CPhysHookMemory {
    void EnsureCapacity(int32_t nNum) {
        if (m_nAllocationCount >= nNum) {
            return;
        }
        uint32_t nExtFlags = static_cast<uint32_t>(m_nGrowSize) & 0xC0000000u;
        if ((nExtFlags & 0x7FFFFFFFu) != 0) {
            return;
        }
        m_pMemory = UtlMemoryRealloc(
            m_pMemory,
            nExtFlags == 0,
            static_cast<size_t>(nNum) * 8u,
            static_cast<size_t>(m_nAllocationCount) * 8u);
        if ((static_cast<uint32_t>(m_nGrowSize) & 0xC0000000u) != 0) {
            m_nGrowSize = static_cast<int32_t>(static_cast<uint32_t>(m_nGrowSize) & 0x3FFFFFFFu);
        }
        m_nAllocationCount = nNum;
    }

    void* m_pMemory;            // +0x00 (+0x20)
    int32_t m_nAllocationCount; // +0x08 (+0x28)
    int32_t m_nGrowSize;        // +0x0c (+0x2c)
};

} // namespace PhysicsHookDetail

// ---- CPhysicsHook ----
class CPhysicsHook : public IGameSystem {
public:
    void InitHookList(); // server.dll:0x8b0a40 (95 B)

    uint64_t m_nHookMeta10;                 // +0x10
    int32_t m_nHookCount;                   // +0x18
    int32_t m_nHookAlign1c;                 // +0x1c
    PhysicsHookDetail::CPhysHookMemory m_HookMem; // +0x20..+0x30
};
static_assert(offsetof(CPhysicsHook, m_HookMem) == 0x20, "CPhysicsHook::m_HookMem");
