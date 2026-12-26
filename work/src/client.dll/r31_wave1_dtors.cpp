#include <stddef.h>
#include <stdint.h>
#include <functional>

#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/tier1/utlvector.h"

// src: RTTI IGameSystem (client.dll:0xd08e00)
class IGameSystem {
public:
    virtual ~IGameSystem() {}
};

// src: guess - CUtlRBTree-like container whose destructor invokes RemoveAll before CUtlMemory teardown (client.dll:0x2c7d60, 0x2d2850)
struct TreeNode_2c7d60 {
    uint16_t m_aLinks[4];
    uint64_t m_nKey;
    uint64_t m_nValue;
};

class CRBTree_2c7d60 {
public:
    void* m_pLessFunc;
    CUtlMemory<TreeNode_2c7d60, unsigned short> m_Elements;
    uint16_t m_Root;
    uint16_t m_NumElements;
    uint16_t m_FirstFree;
    uint16_t m_LastAlloc;
    TreeNode_2c7d60* m_pElements;

    void RemoveAll();
    ~CRBTree_2c7d60() {
        RemoveAll();
    }
};

class CSystem_2c7d60 {
public:
    void* m_pPrimaryVtable;
    IGameSystem m_gameSystem;
    uint64_t m_nOwner;
    uint64_t m_nFlags;
    CRBTree_2c7d60 m_treeItems;
    uint64_t m_nTimestamp;
    uint64_t m_nGeneration;
    CUtlVector<uint64_t> m_vecA;
    CUtlVector<uint64_t> m_vecB;
    CUtlVector<uint64_t> m_vecC;

    ~CSystem_2c7d60();
};

CSystem_2c7d60::~CSystem_2c7d60() {
}

// src: guess - derived class destructor clearing state and three CUtlVector members (client.dll:0x0b5bf0)
class CBase_0b5bf0 {
public:
    ~CBase_0b5bf0();
    void* m_pVtable;
    uint64_t m_aBaseData[10];
};

class CDerived_0b5bf0 : public CBase_0b5bf0 {
public:
    ~CDerived_0b5bf0();
    void Shutdown_0bab70();

    CUtlVector<uint64_t> m_vecA;
    CUtlVector<uint64_t> m_vecB;
    CUtlVector<uint64_t> m_vecC;
};

CDerived_0b5bf0::~CDerived_0b5bf0() {
    Shutdown_0bab70();
}

// src: guess - container destructor with two entries and trailing vector (client.dll:0x3244d0)
struct CSub_3244d0 {
    uint64_t m_aFields[7];
    ~CSub_3244d0();
};

struct CEntry_3244d0 {
    CSub_3244d0 m_sub;
    CUtlVector<uint64_t> m_vecItems;
};

class CHolder_3244d0 {
public:
    CEntry_3244d0 m_entries[2];
    CUtlVector<uint64_t> m_vecExtra;

    ~CHolder_3244d0();
};

CHolder_3244d0::~CHolder_3244d0() {
}

// src: RTTI panorama::CMagnifingScrollList (client.dll:0x0f30b0)
namespace panorama {

class CScrollChild_0f30b0 {
public:
    virtual ~CScrollChild_0f30b0();
};

class CPanelBase_0f30b0 {
public:
    virtual ~CPanelBase_0f30b0();
    uint64_t m_aBaseFields[6];
};

class CMagnifingScrollList : public CPanelBase_0f30b0 {
public:
    ~CMagnifingScrollList() override;

    std::function<void()> m_fnCallback;
    uint64_t m_nState;
    CScrollChild_0f30b0* m_pChild;
    uint64_t m_nReserved;
    CUtlVector<uint64_t> m_vecA;
    uint64_t m_aMid[2];
    CUtlVector<uint64_t> m_vecB;
};

CMagnifingScrollList::~CMagnifingScrollList() {
    delete m_pChild;
}

} // namespace panorama
