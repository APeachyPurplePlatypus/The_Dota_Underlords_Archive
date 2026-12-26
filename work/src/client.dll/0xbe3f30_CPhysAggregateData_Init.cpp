// src: str "C:\buildworker\dac_rel_win64\build\src\physicslib\physaggregatedata.cpp" (client.dll:0xbe3f80);
//      client.dll:0xbe3f30 (426 B, 7ch): CPhysAggregateData::Init() (guess: method name).
#include <stddef.h>
#include <stdint.h>

#include "source2/tier0_fastmutex.h"
#include "source2/tier0_threadtools.h"
#include "source2/tier1/utlvector.h"

class CPhysAggregateData;

// src: guess - global physics aggregate data registry pointed to by client.dll:0x111be48
struct CPhysAggregateDataRegistry {
    void* m_pOwner;                                      // +0x00
    CUtlVector<CPhysAggregateData*> m_vecAggregates;     // +0x08
};
static_assert(offsetof(CPhysAggregateDataRegistry, m_vecAggregates) == 0x08, "m_vecAggregates offset");

// src: guess - CPhysAggregateData (0xd0 B allocated & zero-initialized at client.dll:0xbe28db..0xbe296d)
class CPhysAggregateData {
public:
    void Init();

    CInterlockedIntT<int> m_nRefCount;          // +0x00
    uint16_t m_nFlags;                          // +0x04
    uint16_t m_nAggregateIndex;                 // +0x06
    uint16_t m_nUniqueId;                       // +0x08
    uint16_t m_nPartCount;                      // +0x0a
    int32_t m_nReserved0c;                      // +0x0c
    CUtlVector<void*> m_vecParts;               // +0x10
    CUtlVector<void*> m_vecJoints;              // +0x28
    CUtlVector<void*> m_vecConstraints;         // +0x40
    CUtlVector<void*> m_vecBoneNames;           // +0x58
    CUtlVector<void*> m_vecSurfaceProps;        // +0x70
    void* m_pFeModel;                           // +0x88
    void* m_pBoneRemapTable;                    // +0x90
    void* m_pCollisionAttributes;               // +0x98
    void* m_pEmbeddedKeyValues;                 // +0xa0
    void* m_pCollisionMesh;                     // +0xa8
    void* m_pDebugRenderData;                   // +0xb0
    void* m_pPartShapes;                        // +0xb8
    void* m_pHullData;                          // +0xc0
    void* m_pMeshData;                          // +0xc8
};
static_assert(offsetof(CPhysAggregateData, m_nFlags) == 0x04, "m_nFlags offset");
static_assert(offsetof(CPhysAggregateData, m_nAggregateIndex) == 0x06, "m_nAggregateIndex offset");
static_assert(offsetof(CPhysAggregateData, m_nUniqueId) == 0x08, "m_nUniqueId offset");
static_assert(offsetof(CPhysAggregateData, m_pFeModel) == 0x88, "m_pFeModel offset");
static_assert(offsetof(CPhysAggregateData, m_pCollisionMesh) == 0xa8, "m_pCollisionMesh offset");
static_assert(offsetof(CPhysAggregateData, m_pDebugRenderData) == 0xb0, "m_pDebugRenderData offset");
static_assert(sizeof(CPhysAggregateData) == 0xd0, "CPhysAggregateData size");

// volatile: CThreadFastMutex global lock (client.dll:0x112cb10)
static volatile CThreadFastMutex s_PhysAggregateMutex;
static CPhysAggregateDataRegistry* s_pPhysAggregateRegistry; // src: client.dll:0x111be48
static int s_nNextUniqueId;                                  // src: client.dll:0x112cb20

// src: str "C:\buildworker\dac_rel_win64\build\src\physicslib\physaggregatedata.cpp" line 34 (client.dll:0xbe3f30, 426 B, 7ch)
void CPhysAggregateData::Init() {
    {
        // volatile: CThreadFastMutex requires volatile this (imp:tier0.dll!?Lock@CThreadFastMutex@@AECAXPEBDHII@Z)
        CAutoLockT<volatile CThreadFastMutex> lock(
            s_PhysAggregateMutex,
            "C:\\buildworker\\dac_rel_win64\\build\\src\\physicslib\\physaggregatedata.cpp",
            34);
        int nIdx = s_pPhysAggregateRegistry->m_vecAggregates.Count();
        m_nAggregateIndex = static_cast<uint16_t>(nIdx);
        s_pPhysAggregateRegistry->m_vecAggregates.AddToTail(this);
    }
    m_nRefCount = 0;
    m_nUniqueId = static_cast<uint16_t>(s_nNextUniqueId++);
    m_nFlags = 0;
    m_pDebugRenderData = nullptr;
    m_pCollisionMesh = nullptr;
    m_pFeModel = nullptr;
}
