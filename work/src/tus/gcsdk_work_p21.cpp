// src: RTTI (.?AVCOutputToStdOut@GCSDK@@ in server.dll & client.dll).
// Reconstructed Source 2 Paired GCSDK & Wildcard Matcher TU.

#include "source2/gcsdk_work_p21.h"

// ---------------------------------------------------------------------------
// 1. Wildcard tree matcher
// ---------------------------------------------------------------------------
bool CWildcardTreeNode::BMatchesPattern(const char* pszPattern) const {
    const char* pszName = m_pszName ? m_pszName : "";
    if (V_CompareNameWithWildcards(pszPattern, pszName, false) == 0) {
        return true;
    }
    const CWildcardTreeNode* pChild = m_pFirstChild;
    while (pChild) {
        if (pChild->BMatchesSelf(pszPattern)) {
            return true;
        }
        CWildcardTreeLink* pLink = pChild->m_pNextLink;
        pChild = pLink ? pLink->m_pNext : nullptr;
    }
    return false;
}

namespace GCSDK {

// ---------------------------------------------------------------------------
// 3. GCSDK COutputToStdOut & CSharedObject::BIsKeyEqual
// ---------------------------------------------------------------------------
void DumpProtoToStdOut(const void* pMsg, int nIndent, bool bBrief) {
    COutputToStdOut out;
    DumpProtoToOutput(pMsg, &out, nIndent, bBrief);
}

bool CSharedObjectKeyOps::BIsKeyEqual(const CSharedObjectKeyOps& rhs) const {
    if (GetTypeID() != rhs.GetTypeID()) {
        return false;
    }
    return !BIsKeyLess(rhs) && !rhs.BIsKeyLess(*this);
}

// ---------------------------------------------------------------------------
// 4. GCSDK WorkThreadPool shutdown/dispatch & BufferPool helpers
// ---------------------------------------------------------------------------
bool DispatchJobMgrCompletedWorkItems(void* pJobMgr, void* pWorkPool) {
    if (g_VProfCurrentProfile.m_nEnabled != 0) {
        g_VProfCurrentProfile.EnterScope("CJobImplClassMgr -- Dispatch completed work items", 0, "Jobs/Coroutines", false, 4);
        bool bRes = DispatchCompletedWorkItemsRaw(pWorkPool, pJobMgr, pWorkPool);
        g_VProfCurrentProfile.ExitScope();
        return bRes;
    }
    return DispatchCompletedWorkItemsRaw(pWorkPool, pJobMgr, pWorkPool);
}

void CJobMgrWorkPoolShutdown::ShutdownAndDestroy() {
    StopWorkThreads();
    GetGlobalReg()->SetMode(3);
    GetGlobalReg()->UnregisterCallback(&DispatchJobMgrCompletedWorkItems, this);
    m_Aux.DestroyAuxState();
    DestroyWorkPool();
}

void CJobMgrWorkPoolShutdown::StopAndUnregister() {
    StopWorkThreads();
    GetGlobalReg()->SetMode(3);
    GetGlobalReg()->UnregisterCallback(&DispatchJobMgrCompletedWorkItems, this);
}

// server.dll:0xb56d20
void CRefCountedGCBuffer::AddRef() {
    ++m_nRefCount;
}

void CRefCountedGCBuffer::InitData(uint32_t nSize, const void* pSrc) {
    void* pBuf = g_GCBufferDataPool.AllocBytes(nSize);
    m_pData = pBuf;
    m_nSize = nSize;
    if (pSrc) {
        memcpy(pBuf, pSrc, static_cast<size_t>(nSize));
    }
    ++m_nRefCount;
}

void CRefCountedGCBuffer::Release() {
    if (--m_nRefCount == 0) {
        if (m_pData) {
            g_GCBufferDataPool.FreeBytes(m_pData);
        }
        --g_nGCActiveBufferCount;
        g_GCBufferNodePool.FreeNode(this);
    }
}

} // namespace GCSDK
