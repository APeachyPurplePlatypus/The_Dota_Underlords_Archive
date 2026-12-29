// src: str `"%p::%p:%d"`, `"ATTEMPTED TO DECOMMIT OWNED MEMORY STACK SPACE\n"`;
//      imp:tier0.dll!Plat_VirtualAlloc, imp:tier0.dll!Plat_VirtualFree,
//      imp:tier0.dll!Plat_DebugString, imp:tier0.dll!V_snprintf,
//      imp:tier0.dll!Warning, imp:KERNEL32.dll!GetLastError, imp:tier0.dll!g_pMemAlloc;
//      public/tier1/memstack.h, tier1/memstack.cpp
// Reconstructed Source 2 Translation Unit: tier1/memstack.cpp (CMemoryStack::CommitTo)
// Canonical recipe: area=tier1 (`14.29.30148`, `--profile valve`, `/Ob3 /fp:fast /Iwork/include`).

#include "source2/tier1/memstack.h"

static inline IMemAllocTracked* GetTrackedMemAlloc() {
    return reinterpret_cast<IMemAllocTracked*>(g_pMemAlloc);
}

static inline unsigned char* AlignPtr(unsigned char* pVal, unsigned nAlignment) {
    return reinterpret_cast<unsigned char*>(
        (reinterpret_cast<uintptr_t>(pVal) + nAlignment - 1) & ~(static_cast<uintptr_t>(nAlignment) - 1));
}

static inline void UnregisterMemStackStats(CMemoryStack* pStack) {
    if (pStack->m_nStatsHandle != -1) {
        MemAllocExternalStats_t* pStats = GetTrackedMemAlloc()->GetExternalStats(pStack->m_nStatsHandle);
        if (pStats) {
            --pStats->m_nCurrentCount;
            int nCommitted = pStack->GetSize();
            int nHandle = pStack->m_nStatsHandle;
            pStats->m_nCurrentBytes -= nCommitted;
            GetTrackedMemAlloc()->UnlockExternalStats(nHandle);
        }
        pStack->m_nStatsHandle = -1;
    }
}

static inline void RegisterMemStackStats(CMemoryStack* pStack, unsigned nCommitDelta) {
    if (pStack->GetSize() != 0) {
        MemAllocExternalStats_t* pStats = GetTrackedMemAlloc()->LockExternalStats(&pStack->m_nStatsHandle, 1);
        if (pStats) {
            int nSize = pStack->GetSize();
            pStats->m_nCurrentBytes += nSize;
            ++pStats->m_nCurrentCount;
            if (nCommitDelta != 0) {
                pStats->m_nTotalBytes += nCommitDelta;
                ++pStats->m_nTotalCount;
            }
            GetTrackedMemAlloc()->UnlockExternalStats(pStack->m_nStatsHandle);
        }
    }
}

// src: public/tier1/memstack.h CMemoryStack::CommitTo (server.dll:0xbf8820, client.dll:0xc1c790, 652 B)
bool CMemoryStack::CommitTo(unsigned char* pNextAlloc) {
    unsigned char* pNewCommitLimit = AlignPtr(pNextAlloc, m_commitSize);
    unsigned commitSize = static_cast<unsigned>(pNewCommitLimit - m_pCommitLimit);

    if (m_pCommitLimit + commitSize > m_pAllocLimit) {
        GetTrackedMemAlloc()->OnOutOfMemory(commitSize);
        return false;
    }

    if (pNewCommitLimit > m_pCommitLimit) {
        if (GetSize() != 0) {
            UnregisterMemStackStats(this);
        }
        if (!Plat_VirtualAlloc(m_pCommitLimit, commitSize, 2, 3, nullptr)) {
            uint32_t err = GetLastError();
            char buf[128];
            V_snprintf(buf, sizeof(buf), "%p::%p:%d", m_pBase, m_pCommitLimit, err);
            Plat_DebugString(buf);
            GetTrackedMemAlloc()->OnOutOfMemory(commitSize);
            return false;
        }
        m_pCommitLimit = pNewCommitLimit;
        RegisterMemStackStats(this, commitSize);
    } else if (pNewCommitLimit < m_pCommitLimit) {
        if (m_pNextAlloc > pNewCommitLimit) {
            Warning("ATTEMPTED TO DECOMMIT OWNED MEMORY STACK SPACE\n");
            pNewCommitLimit = AlignPtr(m_pNextAlloc, m_commitSize);
        }
        if (pNewCommitLimit < m_pCommitLimit) {
            unsigned decommitSize = static_cast<unsigned>(m_pCommitLimit - pNewCommitLimit);
            if (decommitSize != 0) {
                UnregisterMemStackStats(this);
                Plat_VirtualFree(pNewCommitLimit, decommitSize, 4);
                m_pCommitLimit = pNewCommitLimit;
                RegisterMemStackStats(this, 0);
            }
        }
    }

    return true;
}
