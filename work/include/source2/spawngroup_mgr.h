#pragma once
// src: RTTI (.?AVCSpawnGroupMgrGameSystem@@ in client.dll)
// Canonical Source 2 client CSpawnGroupMgrGameSystem header.

#include <stddef.h>
#include <stdint.h>

#include "tier0_memalloc.h"

struct SpawnGroupEntityDesc_t {
    void* m_pDesc;
};

template <typename T>
struct SpawnGroupUtlMemory {
    T* m_pMemory;
    int32_t m_nAllocationCount;
    int32_t m_nGrowSize;

    void Purge() {
        if ((m_nGrowSize & static_cast<int32_t>(0xC0000000u)) == 0) {
            if (m_pMemory) {
                g_pMemAlloc->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }
};

template <typename T>
struct SpawnGroupUtlVector {
    int32_t m_Size;
    SpawnGroupUtlMemory<T> m_Memory;

    void Purge() {
        m_Size = 0;
        m_Memory.Purge();
    }
};
static_assert(sizeof(SpawnGroupUtlVector<void*>) == 0x18, "SpawnGroupUtlVector size");

class CSpawnGroupMgrGameSystem {
public:
    virtual void v00();

    uint8_t m_OpaqueHead[0x60];               // +0x08..+0x68 // RULE-EXCEPTION: filler-member, opaque CSpawnGroupMgrGameSystem fields before m_vecQueueA (+0x68)
    SpawnGroupUtlVector<void*> m_vecQueueA;   // +0x68..+0x80
    SpawnGroupUtlVector<void*> m_vecQueueB;   // +0x80..+0x98

    SpawnGroupEntityDesc_t GetEntityDesc(uint32_t hSpawnGroup);
    void Shutdown();
    int VFunc_11(void* arg1, void* arg2, void* arg3);
    unsigned char VFunc_12(void* arg1, void* arg2);
    void* VFunc_14(void* arg1, void* arg2, void* arg3);
};
static_assert(offsetof(CSpawnGroupMgrGameSystem, m_vecQueueA) == 0x68, "m_vecQueueA offset");
static_assert(offsetof(CSpawnGroupMgrGameSystem, m_vecQueueB) == 0x80, "m_vecQueueB offset");
