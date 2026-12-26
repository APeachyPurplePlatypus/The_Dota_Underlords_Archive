// src: RTTI + schema (`work/schemas/server.dll.json`, `CSchemaUtlVectorManipulator<VecT, ElemT>`
//            `Swap`, `RemoveMultiple`, and `SetCount` across server.dll & client.dll:
//            leaders server.dll @ 0x0c2e00 [134 B, CUtlString::Swap], 0x0c2d60 [152 B, CUtlString::RemoveMultiple],
//            0x0c2cd0 [135 B, 5 chunks, CUtlString::SetCount], 0x4341a0 [163 B, CAnimationLayer::RemoveMultiple],
//            0x0c2c10 [167 B, CDAC_NPC_Incident::Swap], 0x0c2aa0 [136 B, 5 chunks, CDAC_NPC_Incident::SetCount],
//            0x0c2b30 [200 B, 5 chunks, CDAC_NPC_Incident::RemoveMultiple],
//            0x3c3b50 [149 B, 5 chunks, CTimeOfDayDynamicValues::SetCount],
//            0x3c3bf0 [202 B, 5 chunks, CTimeOfDayDynamicValues::RemoveMultiple],
//            0x827250 [454 B, interactions_data_t::Swap], 0x3deee0 [185 B, ragdollelement_t::Swap],
//            0xa73c30 [150 B, Relationship_t::Swap], 0x44b220 [122 B, CNetworkedIKProceduralTargetContext::Swap],
//            0x433ce0 [91 B, ResponseContext_t::Swap], 0x4450f0 [67 B, magnetted_objects_t::Swap])
// Compiled with: `./work/toolchain/compile.sh --profile valve --toolset 14.29 --out <obj> <src>`

#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "source2/server_entities.h"
#include "source2/game_vector_element_types.h"
#include "source2/interactions_data.h"
#include "source2/mathlib_types.h"
#include "source2/networked_ik_target_context.h"
#include "source2/server_animating_controller.h"
#include "source2/server_dac_npc_incident.h"
#include "source2/server_phys_magnet_objects.h"
#include "source2/server_response_context.h"
#include "source2/tier1/utlvector.h"
#include "source2/tier1_containers.h"
#include "source2/time_of_day_dynamic.h"

template <typename T, int N>
struct CNetworkUtlVectorFixed {
    int32_t m_Size;
    alignas(8) T m_pMemory[N];

    int InsertMultipleBefore(int nElem, int nNum);
    T& operator[](int i) { return m_pMemory[i]; }

    void ShiftElementsLeft(int nElem, int nNum) {
        int nNumToMove = m_Size - nElem - nNum;
        if ((nNumToMove > 0) && (nNum > 0)) {
            memmove(&m_pMemory[nElem], &m_pMemory[nElem + nNum], static_cast<size_t>(nNumToMove) * sizeof(T));
        }
    }

    void RemoveMultiple(int nElem, int nNum) {
        for (int i = nElem + nNum; --i >= nElem;) {
            Destruct(&m_pMemory[i]);
        }
        ShiftElementsLeft(nElem, nNum);
        m_Size -= nNum;
    }

    void RemoveMultipleFromTail(int nNum) {
        for (int i = m_Size - nNum; i < m_Size; ++i) {
            Destruct(&m_pMemory[i]);
        }
        m_Size -= nNum;
    }

    void SetCountNonDestructively(int nCount) {
        int nDelta = nCount - m_Size;
        if (nDelta > 0) {
            InsertMultipleBefore(m_Size, nDelta);
        } else if (nDelta < 0) {
            RemoveMultipleFromTail(-nDelta);
        }
    }
};
using CTimeOfDayFixedVec = CNetworkUtlVectorFixed<CTimeOfDayDynamicValues, 8>;
static_assert(offsetof(CTimeOfDayFixedVec, m_pMemory) == 0x08, "m_pMemory");

template <typename VecT, typename ElemT>
class CSchemaUtlVectorManipulator {
public:
    virtual void SetCount(void* pVec, int nCount) {
        static_cast<VecT*>(pVec)->SetCountNonDestructively(nCount);
    }
    virtual void RemoveMultiple(void* pVec, int nElem, int nNum) {
        static_cast<VecT*>(pVec)->RemoveMultiple(nElem, nNum);
    }
    virtual void Swap(void* pVec, int i, int j) {
        VecT& vec = *static_cast<VecT*>(pVec);
        ElemT tmp;
        tmp = vec[i];
        vec[i] = vec[j];
        vec[j] = tmp;
    }
};

void* InstantiateManipulators(int nIdx) {
    static CSchemaUtlVectorManipulator<CUtlVector<CUtlString>, CUtlString> m0;
    static CSchemaUtlVectorManipulator<CUtlVector<CDAC_NPC_Incident>, CDAC_NPC_Incident> m1;
    static CSchemaUtlVectorManipulator<CUtlVector<CAnimationLayer>, CAnimationLayer> m2;
    static CSchemaUtlVectorManipulator<CNetworkUtlVectorFixed<CTimeOfDayDynamicValues, 8>, CTimeOfDayDynamicValues> m3;
    static CSchemaUtlVectorManipulator<CUtlVector<magnetted_objects_t>, magnetted_objects_t> m4;
    static CSchemaUtlVectorManipulator<CUtlVector<Relationship_t>, Relationship_t> m5;
    static CSchemaUtlVectorManipulator<CUtlVector<ResponseContext_t>, ResponseContext_t> m6;
    static CSchemaUtlVectorManipulator<CUtlVector<ragdollelement_t>, ragdollelement_t> m7;
    static CSchemaUtlVectorManipulator<CUtlVector<CNetworkedIKProceduralTargetContext>, CNetworkedIKProceduralTargetContext> m8;
    static CSchemaUtlVectorManipulator<CUtlVector<interactions_data_t>, interactions_data_t> m9;
    void* arr[] = { &m0, &m1, &m2, &m3, &m4, &m5, &m6, &m7, &m8, &m9 };
    return arr[nIdx];
}
