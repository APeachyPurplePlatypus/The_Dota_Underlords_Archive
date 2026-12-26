// src: RTTI (.?AVCrr2Payload@@, .?AVCResponseCriteriaSet@@, .?AVCCoJob@@ in server.dll & client.dll);
// Reconstructed Source 2 Paired 2-DLL tier1 / rr2 / CCoJob Translation Unit.

#include "source2/tier1_rr2_p19.h"

// 1. CConCommandPlaceholderList::Remove (server:0xbdb1b0, client:0xbf98e0; 4ch, 119 B x2)
void RemoveConCommandPlaceholder(void* pCmd) {
    CConCommandPlaceholderNode* pCur = g_pConCommandPlaceholderHead;
    if (!pCur) {
        return;
    }
    CConCommandPlaceholderNode** ppPrev = &g_pConCommandPlaceholderHead;
    do {
        CConCommandPlaceholderNode* pNext = pCur->m_pNext;
        if (pCur->m_pCommand == pCmd) {
            delete pCur;
            *ppPrev = pNext;
            return;
        }
        ppPrev = &pCur->m_pNext;
        pCur = pNext;
    } while (pCur);
}

// 2. CResponseCriteriaSet::Reset (server:0xbd6ae0, client:0xbf4290; 25 B x2)
void CResponseCriteriaSet::Reset() {
    PurgeResponseCriteriaFields(this);
    ReleaseResponseCriteriaPool(g_pResponseCriteriaPool);
}

// 3. Crr2Payload::CalcSize (server:0xbd8da0; 256 B, exact-refs)
size_t Crr2Payload::CalcSize() const {
    size_t nTotal = sizeof(void*);
    int nCount = 0;
    for (int i = 0; i < m_nEntryCount; ++i) {
        nTotal += sizeof(RR2PayloadEntry_t) + static_cast<size_t>(m_pEntries[i].m_nSubCount) * 96;
        ++nCount;
    }
    size_t nAllocSize = m_pEntries ? static_cast<IMemAllocSizedP18*>(g_pMemAlloc)->GetSize(m_pEntries) : 0;
    int nAllocCount = static_cast<int>(nAllocSize / sizeof(RR2PayloadEntry_t));
    if (nCount < nAllocCount) {
        size_t nAllocSize2 = m_pEntries ? static_cast<IMemAllocSizedP18*>(g_pMemAlloc)->GetSize(m_pEntries) : 0;
        int nAllocCount2 = static_cast<int>(nAllocSize2 / sizeof(RR2PayloadEntry_t));
        nTotal += static_cast<size_t>(nAllocCount2 - nCount) * sizeof(RR2PayloadEntry_t);
    }
    return nTotal;
}

// 4. CCoJob::GetName (client:0xbfbae0, server:0xbe9ed0; 93 B x2)
const char* CCoJob::GetName() const {
    if (m_pchJobName && m_pchJobName[0] != '\0') {
        return m_pchJobName;
    }
    if (m_pJobType) {
        return m_pJobType->m_pchName;
    }
    const char* pszRaw = typeid(*this).raw_name();
    if (pszRaw[0] == '.' && pszRaw[1] == '?' && pszRaw[2] == 'A') {
        pszRaw += 4;
    }
    if (pszRaw[0] == '?' && pszRaw[1] == '$') {
        pszRaw += 2;
    }
    return pszRaw;
}

// 5. CCoJob::GetYieldDesc (client:0xbfbb40, server:0xbe9f30; 3ch, 221 B x2)
static const char* const s_CoJobPauseNames[10] = {
    "active",
    "not started",
    "netmsg",
    "sleep for time",
    "waiting for lock",
    "yielding",
    "SQL",
    "work item",
    "job",
    "manual",
};

const char* CCoJob::GetYieldDesc() const {
    if (m_ePauseReason < 10) {
        if (m_ePauseReason != 4) {
            const char* pszReason = (static_cast<uint32_t>(m_ePauseReason) <= 9u)
                ? s_CoJobPauseNames[m_ePauseReason]
                : "undefined";
            if (!m_pchPauseDetail) {
                return pszReason;
            }
            g_CoJobDescBuffer.Format("%s: %s", pszReason, m_pchPauseDetail);
            return g_CoJobDescBuffer.m_szData;
        }
        g_CoJobDescBuffer.Format(
            "WOL: 0x%p (%s)",
            m_pWaitingOnLock,
            m_pWaitingOnLock ? m_pWaitingOnLock->GetName() : "null");
        return g_CoJobDescBuffer.m_szData;
    }
    return "undefined";
}

// 6. CCoJob::StartDelayed (client:0xbfc110, server:0xbea500; 73 B x2)
void CCoJob::StartDelayed(void* pParam) {
    m_pvStartParam = pParam;
    GetCoJobManager()->CheckThreadID();
    InitDebugInfo();
    m_ePauseReason = 5;
    m_pchPauseDetail = "DelayedStart";
    GetCoJobManager()->AddDelayedJobToYieldList(*this);
}

// 7. CCoJob::Start (client:0xbfc160, server:0xbea550; 116 B x2)
void CCoJob::Start(void* pParam) {
    if (g_bCoJobDelayedStart) {
        m_pvStartParam = pParam;
        GetCoJobManager()->CheckThreadID();
        InitDebugInfo();
        m_ePauseReason = 5;
        m_pchPauseDetail = "DelayedStart";
        GetCoJobManager()->AddDelayedJobToYieldList(*this);
    } else {
        m_pvStartParam = pParam;
        GetCoJobManager()->CheckThreadID();
        InitDebugInfo();
        Continue();
    }
}
