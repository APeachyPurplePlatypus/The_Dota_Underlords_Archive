// src: str `"unknown"`;
//      imp:tier0.dll!Plat_VirtualAlloc, imp:tier0.dll!Plat_VirtualFree, imp:KERNEL32.dll!GetSystemInfo
// Reconstructed Source 2 Translation Unit: tier1/memstack.cpp
// Canonical recipe: area=tier1 (`14.29.30037`, `--profile valve`, zero `/d2`).

#include "source2/tier1/memstack.h"

namespace {
inline IMemAllocTracked* GetTrackedMemAlloc() {
    return reinterpret_cast<IMemAllocTracked*>(g_pMemAlloc);
}
} // namespace

CMemoryStack::CMemoryStack() // src: server.dll:0xbf86e0, client.dll:0xc1c650 (96B)
    : m_pNextAlloc(nullptr)
    , m_pCommitLimit(nullptr)
    , m_pAllocLimit(nullptr)
    , m_pHighWaterMark(nullptr)
    , m_pBase(nullptr)
    , m_maxSize(0)
    , m_alignment(16)
    , m_commitSize(0)
    , m_minCommit(0)
    , m_nStatsHandle(-1)
    , m_sName("unknown") {}

CMemoryStack::~CMemoryStack() { // src: server.dll:0xbf8740, client.dll:0xc1c6b0 (220B)
    if (m_pBase) {
        Term();
    }
}

void CMemoryStack::FreeAll(bool bDecommit) { // src: server.dll:0xbf8ab0, client.dll:0xc1ca20 (168B)
    if (m_pBase && m_pCommitLimit - m_pBase > 0) {
        if (bDecommit) {
            if (m_nStatsHandle != -1) {
                MemAllocExternalStats_t* pStats = GetTrackedMemAlloc()->GetExternalStats(m_nStatsHandle);
                if (pStats) {
                    int nCommitted = GetSize();
                    --pStats->m_nCurrentCount;
                    pStats->m_nCurrentBytes -= nCommitted;
                    GetTrackedMemAlloc()->UnlockExternalStats(m_nStatsHandle);
                }
                m_nStatsHandle = -1;
            }
            Plat_VirtualFree(m_pBase, static_cast<size_t>(m_pCommitLimit - m_pBase), 4);
            m_pCommitLimit = m_pBase;
        }
        m_pNextAlloc = m_pBase;
    }
}

void CMemoryStack::Term() { // src: inlined in ~CMemoryStack (server.dll:0xbf8740)
    FreeAll(true);
    if (m_pBase) {
        Plat_VirtualFree(m_pBase, m_maxSize, 8);
        m_pBase = nullptr;
        m_pNextAlloc = nullptr;
        m_pCommitLimit = nullptr;
        m_pHighWaterMark = nullptr;
        m_maxSize = 0;
    }
}

bool CMemoryStack::Init(const char* pszName, unsigned maxSize, unsigned commitSize, unsigned initialCommit, unsigned alignment) { // src: server.dll:0xbf8b60, client.dll:0xc1cad0 (455B, 3 chunks)
    m_sName.Set(pszName);
    m_maxSize = maxSize;
    m_alignment = AlignValue(alignment, 4);

    MemStackSystemInfo_t sysInfo;
    GetSystemInfo(&sysInfo);
    unsigned nPageSize = sysInfo.dwPageSize;
    unsigned nGranularity = sysInfo.dwAllocationGranularity;

    if (commitSize == 0) {
        m_commitSize = nPageSize;
    } else {
        m_commitSize = AlignValue(commitSize, nPageSize);
    }

    m_maxSize = AlignValue(AlignValue(m_maxSize, m_commitSize), nGranularity);

    m_pBase = static_cast<unsigned char*>(Plat_VirtualAlloc(nullptr, m_maxSize, 1, 0, nullptr));
    if (!m_pBase) {
        GetTrackedMemAlloc()->OnOutOfMemory(0);
        return false;
    }

    m_pNextAlloc = m_pBase;
    m_pCommitLimit = m_pBase;

    if (initialCommit != 0) {
        initialCommit = AlignValue(initialCommit, m_commitSize);
        if (!Plat_VirtualAlloc(m_pBase, initialCommit, 2, 3, nullptr)) {
            GetTrackedMemAlloc()->OnOutOfMemory(initialCommit);
            return false;
        }
        m_pCommitLimit += initialCommit;
        m_minCommit = initialCommit;
        MemAllocExternalStats_t* pStats = GetTrackedMemAlloc()->LockExternalStats(&m_nStatsHandle, 1);
        if (pStats) {
            int nSize = GetSize();
            ++pStats->m_nCurrentCount;
            pStats->m_nCurrentBytes += nSize;
            if (initialCommit != 0) {
                pStats->m_nTotalBytes += initialCommit;
                ++pStats->m_nTotalCount;
            }
            GetTrackedMemAlloc()->UnlockExternalStats(m_nStatsHandle);
        }
    }

    m_pHighWaterMark = m_pNextAlloc;
    m_pAllocLimit = m_pBase + m_maxSize;
    return m_pBase != nullptr;
}
