// src: RTTI (.?AVC_BaseFlex@@) - C_BaseFlex::BaseFlexPostDataA (client.dll:0x7d3740, 333 B)
// Resizes m_flexWeight and lazily allocates/frees flex controller tracking vector at +0x930.
#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>

#include "source2/client_entities.h"
#include "source2/tier1/utlmemory.h"

extern int32_t GetModelFlexControllerCount(void* pModel, int32_t nArg); // src: guess - client.dll:0xaec3d0

// guess: name
template <typename T>
struct FlexUtlVector {
    int32_t m_Size;
    CUtlMemory<T> m_Memory;

    FlexUtlVector() : m_Size(0), m_Memory() {}

    ~FlexUtlVector() {
        Purge();
    }

    void RemoveAll() {
        m_Size = 0;
    }

    void Purge() {
        RemoveAll();
        m_Memory.Purge();
    }

    void InsertMultipleBefore(int elem, int num); // src: guess - client.dll:0x0c39c0 / 0x7e90b0

    void SetCount(int count) {
        int nDelta = count - m_Size;
        if (nDelta > 0) {
            InsertMultipleBefore(m_Size, nDelta);
        } else if (nDelta < 0) {
            m_Size = count;
        }
    }
};

inline FlexUtlVector<uint32_t>* AllocFlexVector() {
    auto* pMem = static_cast<FlexUtlVector<uint32_t>*>(g_pMemAlloc->Alloc(sizeof(FlexUtlVector<uint32_t>)));
    if (pMem) {
        return new (pMem) FlexUtlVector<uint32_t>();
    }
    return nullptr;
}


// client.dll:0x7d3740 (333 B)
void C_BaseFlex::BaseFlexPostDataA() {
    CSkeletonInstance* pSkeleton = m_pGameSceneNode->GetSkeletonInstance();
    void** ppModel = static_cast<void**>(pSkeleton->m_modelState.m_hModel);
    int32_t nCount = (ppModel && *ppModel)
        ? GetModelFlexControllerCount(*ppModel, 1)
        : 0;

    auto* pWeights = reinterpret_cast<FlexUtlVector<float>*>(m_flexWeight);
    pWeights->SetCount(nCount);

    auto** ppControllers = reinterpret_cast<FlexUtlVector<uint32_t>**>(m_blinktoggle + 0x60);
    FlexUtlVector<uint32_t>* pControllers = *ppControllers;
    if (nCount == 0) {
        if (pControllers) {
            delete pControllers;
            *ppControllers = nullptr;
        }
    } else {
        if (!pControllers) {
            pControllers = AllocFlexVector();
            *ppControllers = pControllers;
        }
        pControllers->SetCount(nCount);
    }
}
