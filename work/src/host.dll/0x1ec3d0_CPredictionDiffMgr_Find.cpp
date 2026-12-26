// src: CPredictionDiffMgr (RTTI, host.dll). Records, per split-screen slot and entity, the fields whose predicted value
//      differed from the networked one. Descriptive member names (guess) unless noted.

#include <stddef.h>
#include <stdint.h>

#include "../../include/source2/tier1/utlrbtree.h"
#include "../../include/source2/tier1/utlstring.h"
#include "../../include/source2/tier1/utlvector.h"

// guess: interface shape; only its vtable pointer matters here
class IPredictionDiffMgr {
public:
    virtual void* QueryInterface(const char* pInterfaceName) = 0;
};

// sizeof 0x50; copied at host.dll:0x1ebdf4 (name through CUtlString, then 64 value bytes and the severity)
struct CPredictionDiffEntry {
    CUtlString m_sFieldName;     // +0x00
    uint64_t m_nSampleValues[8]; // +0x08
    uint32_t m_nDiffSeverity;    // +0x48
};
static_assert(sizeof(CPredictionDiffEntry) == 0x50, "CPredictionDiffEntry");

// src: str "CUtlRBTree<class CDiffInfo,int,bool (__cdecl*)(class CDiffInfo const &,...", host.dll:0x33e800
class CDiffInfo {
public:
    int m_nEntityIndex;                          // +0x00
    CUtlVector<CPredictionDiffEntry> m_vecDiffs; // +0x08
    uint64_t m_nUnknown20;                       // +0x20 not recovered: the tree nodes are 0x38 bytes, the copy at
                                                 //       host.dll:0x1ecf49 leaves this part out

    // src: host.dll:0x1eb8d0
    static bool Less(const CDiffInfo& lhs, const CDiffInfo& rhs) { return lhs.m_nEntityIndex < rhs.m_nEntityIndex; }
};
static_assert(sizeof(CDiffInfo) == 0x28, "CDiffInfo");

typedef CUtlRBTree<CDiffInfo, int> DiffTree_t;

struct SplitScreenDiffs_t {
    DiffTree_t m_Current;  // +0x00
    DiffTree_t m_Previous; // +0x30 str "prev"
};
static_assert(sizeof(SplitScreenDiffs_t) == 0x60, "SplitScreenDiffs_t");

class CPredictionDiffMgr : public IPredictionDiffMgr {
public:
    void* QueryInterface(const char* pInterfaceName) override;

    int FindDiff(int nSlot, int nEntityIndex);
    bool HasDiff(int nSlot, int nEntityIndex);

private:
    CUtlVector<void*> m_vecRegistrations; // +0x08
    uint64_t m_nUnknown20;                // +0x20 not recovered
    SplitScreenDiffs_t m_Diffs[4];        // +0x28
};
static_assert(sizeof(CPredictionDiffMgr) == 0x1a8, "CPredictionDiffMgr");

// src: host.dll:0x1ec540 (311 B)
int CPredictionDiffMgr::FindDiff(int nSlot, int nEntityIndex) {
    const DiffTree_t& previousDiffs = m_Diffs[nSlot].m_Previous;
    CDiffInfo search;
    search.m_nEntityIndex = nEntityIndex;
    return previousDiffs.Find(search);
}

// src: host.dll:0x1ec3d0 (358 B)
bool CPredictionDiffMgr::HasDiff(int nSlot, int nEntityIndex) {
    const DiffTree_t& previousDiffs = m_Diffs[nSlot].m_Previous;
    CDiffInfo search;
    search.m_nEntityIndex = nEntityIndex;
    return previousDiffs.IsValidIndex(previousDiffs.Find(search));
}
