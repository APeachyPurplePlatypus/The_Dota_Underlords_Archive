#pragma once
// src: RTTI (.?AVCOutputToStdOut@GCSDK@@ in server.dll & client.dll);
//      imp:tier0.dll!V_CompareNameWithWildcards, tier0.dll!V_stricmp_fast,
//          tier0.dll!g_VProfCurrentProfile, tier0.dll!CVProfile::EnterScope, tier0.dll!CVProfile::ExitScope;
//      str "Jobs/Coroutines", "CJobImplClassMgr -- Dispatch completed work items";
//      verified against server.dll:0xb15270, 0xb4efd0..0xb56d80 &
//      client.dll:0xa6a460, 0xa9e890..0xaa4310 (paired GCSDK & wildcard helpers).
// Standalone Source 2 paired GCSDK & wildcard matcher declarations
// (reads frozen gcsdk_p19.h, econ_item.h, tier0_memalloc.h, tier1/utlvector.h, and loopmodegame.h
//  100% read-only; zero frozen-header edits, zero opaque filler, zero ODR duplicates).

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "source2/gcsdk_p19.h"
#include "source2/econ_item.h"
#include "source2/tier1/utlhashmaplarge.h"

extern "C" {
__declspec(dllimport) int V_CompareNameWithWildcards(const char* pszWildcard, const char* pszName, bool bCaseSensitive); // src: imp:tier0.dll!V_CompareNameWithWildcards
__declspec(dllimport) int V_stricmp_fast(const char* s1, const char* s2);                                                // src: imp:tier0.dll!V_stricmp_fast
}

// ---------------------------------------------------------------------------
// 1. Wildcard tree matcher (server.dll:0xb15270 / client.dll:0xa6a460, 123 B x2)
// ---------------------------------------------------------------------------
struct CWildcardTreeLink {
    void* m_pOwnerNode;                // +0x00
    void* m_pParentLink;               // +0x08
    void* m_pPrevLink;                 // +0x10
    class CWildcardTreeNode* m_pNext;  // +0x18
};
static_assert(offsetof(CWildcardTreeLink, m_pNext) == 0x18, "CWildcardTreeLink::m_pNext");

class CWildcardTreeNode {
public:
    bool BMatchesSelf(const char* pszPattern) const;    // src: server.dll:0xb318c0
    bool BMatchesPattern(const char* pszPattern) const; // src: server.dll:0xb15270 / client.dll:0xa6a460 (123 B x2)

    void* m_pOwner;                   // +0x00
    CWildcardTreeNode* m_pFirstChild; // +0x08
    void* m_pParent;                  // +0x10
    void* m_pPrevSibling;             // +0x18
    const char* m_pszName;            // +0x20
    void* m_pUserData;                // +0x28
    void* m_pExtra;                   // +0x30
    CWildcardTreeLink* m_pNextLink;   // +0x38
};
static_assert(offsetof(CWildcardTreeNode, m_pszName) == 0x20, "CWildcardTreeNode::m_pszName");
static_assert(offsetof(CWildcardTreeNode, m_pNextLink) == 0x38, "CWildcardTreeNode::m_pNextLink");

class CCoJob; // tier1/cojobmgr.h

namespace GCSDK {

// ---------------------------------------------------------------------------
// 3. GCSDK COutputToStdOut & CSharedObject::BIsKeyEqual (server.dll:0xb50630, 0xb516b0)
// ---------------------------------------------------------------------------
class COutputToStdOut {
public:
    virtual void EmitLine(const char* pszText);
};

extern void DumpProtoToOutput(const void* pMsg, COutputToStdOut* pOut, int nIndent, bool bBrief); // src: server.dll:0xb4f8b0
void DumpProtoToStdOut(const void* pMsg, int nIndent, bool bBrief);                               // src: server.dll:0xb50630 / client.dll:0xa9fed0 (38 B x2)

class CSharedObjectKeyOps : public CSharedObject {
public:
    bool BIsKeyEqual(const CSharedObjectKeyOps& rhs) const;        // src: server.dll:0xb516b0 / client.dll:0xa9a960 (114 B x2, exact-refs)
};

// ---------------------------------------------------------------------------
// 4. GCSDK WorkThreadPool shutdown/dispatch & BufferPool helpers (server.dll:0xb56970..0xb56d80)
// ---------------------------------------------------------------------------
struct CGlobalRegHandle {
    void SetMode(int nMode);                                                  // src: server.dll:0xbf2070
    void UnregisterCallback(bool (*pfn)(void*, void*), void* pContext);       // src: server.dll:0xbf5080
};
extern CGlobalRegHandle* GetGlobalReg();                                      // src: server.dll:0xbf1ff0
extern bool DispatchCompletedWorkItemsRaw(void* pPool, void* pJobMgr, void* pArg2); // src: server.dll:0xb588f0
bool DispatchJobMgrCompletedWorkItems(void* pJobMgr, void* pWorkPool);        // src: server.dll:0xb56c30 / client.dll:0xaa41c0 (136 B x2)

struct CJobMgrWorkPoolAux {
    void DestroyAuxState();   // src: server.dll:0x1dd410
};

class CJobMgrWorkPoolShutdown : public CWorkThreadPool {
public:
    void DestroyWorkPool();    // src: server.dll:0xb580e0
    void ShutdownAndDestroy(); // src: server.dll:0xb56970 / client.dll:0xaa3f00 (80 B x2)
    void StopAndUnregister();  // src: server.dll:0xb56cd0 / client.dll:0xaa4260 (60 B x2)

    CJobMgrWorkPoolAux m_Aux;  // +0x150
};
static_assert(offsetof(CJobMgrWorkPoolShutdown, m_pJobNotifyTarget) == 0x138, "CJobMgrWorkPoolShutdown::m_pJobNotifyTarget");
static_assert(offsetof(CJobMgrWorkPoolShutdown, m_Aux) == 0x150, "CJobMgrWorkPoolShutdown::m_Aux");

// The job manager at CGCClient +0x30 (constructed at server.dll:0xb426ef). src: str "CJobImplClassMgr::m_WorkThreadPool"
class CJobImplClassMgr {
public:
    CJobImplClassMgr(); // server.dll:0xb56880 / client.dll:0xaa3e10

    CWorkThreadPool m_WorkThreadPool;             // +0x000
    CUtlHashMapLarge<uint64_t, CCoJob*> m_mapJobs; // +0x150 guess: name and types; no reader found
};
static_assert(offsetof(CJobImplClassMgr, m_mapJobs) == 0x150, "CJobImplClassMgr::m_mapJobs");
static_assert(sizeof(CJobImplClassMgr) == 0x1a8, "CJobImplClassMgr size");

struct CRefCountedBufferPool {
    void* AllocBytes(uint32_t nSize);  // src: server.dll:0xb57570
    void FreeBytes(void* pBytes);      // src: server.dll:0xb577c0
};
struct CRefCountedBufferNodePool {
    void FreeNode(void* pNode);        // src: server.dll:0xbee110
};

extern CRefCountedBufferPool g_GCBufferDataPool;     // src: server.dll:0x12541b0
extern CRefCountedBufferNodePool g_GCBufferNodePool; // src: server.dll:0x1254178
extern int g_nGCActiveBufferCount;                   // src: server.dll:0x1254160

struct CRefCountedGCBuffer {
    int32_t m_nRefCount; // +0x00
    uint32_t m_nSize;    // +0x04
    void* m_pData;       // +0x08

    void AddRef();                                   // src: server.dll:0xb56d20
    void InitData(uint32_t nSize, const void* pSrc); // src: server.dll:0xb56d30 / client.dll:0xaa42c0 (79 B x2)
    void Release();                                  // src: server.dll:0xb56d80 / client.dll:0xaa4310 (67 B x2)
};
static_assert(sizeof(CRefCountedGCBuffer) == 0x10, "CRefCountedGCBuffer size");

} // namespace GCSDK
