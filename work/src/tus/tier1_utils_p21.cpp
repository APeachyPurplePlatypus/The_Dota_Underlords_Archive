// src: RTTI (.?AV?$TypeInfoT@VObject@Reflection@@@Detail@Reflection@@ in server.dll & client.dll);
//      imp:tier0.dll!g_pMemAlloc; str "WakeGotLock".
// Reconstructed Source 2 Paired Tier1 Buffer, CoJobMgr, SplitString & Reflection TypeInfo TU.

#include "source2/tier1_utils_p21.h"

bool CUtlBufferPutOps::CheckPut(int nSize) {
    return CUtlBuffer::CheckPut(nSize);
}

void CHeapFlagBufferFree::ReleaseMemory() {
    if (m_nAllocState > 1) {
        g_pMemAlloc->Free(m_pMemory);
    }
    m_pMemory = nullptr;
}

void* CCoJobMapLookup::FindJobByID(uint64_t nJobID) const {
    int nIdx = FindJobIndex(&nJobID);
    if (nIdx != -1) {
        return m_pEntries[nIdx].m_pJob;
    }
    return nullptr;
}

void CCoJobWakeOps::OnWakeGotLock(CCoJobStateNode* pJob) {
    if (pJob->m_eState == 4) {
        NotifyWakeInternal(pJob);
        pJob->TransitionState(5, "WakeGotLock");
    }
}

namespace Reflection {
namespace Detail {

bool CTypeInfoHierarchy::IsDerivedFrom(uint32_t nTypeID) const {
    if (m_nTypeID == nTypeID) {
        return true;
    }
    for (const TypeInfoBaseEntry_t* p = m_pBases; p != m_pBases + m_nBaseCount; ++p) {
        if (p->m_pBaseType->IsDerivedFrom(nTypeID)) {
            return true;
        }
    }
    return false;
}

} // namespace Detail
} // namespace Reflection
