// src: guess - derived class destructor purging three CUtlVector members and calling 0xa5a700 + 0xc068d0 (client.dll:0xa4b890, 383 B)
// Area recipe: tier1 (14.29.30148 valve /Ob3 /fp:fast).

#include "source2/tier1/utlvector.h"

class CBasePanelNode {
public:
    ~CBasePanelNode(); // client.dll:0xc068d0
};

// Evidenced offsets from client.dll:0xc068d0 (+0x08, +0x28, +0x30) and client.dll:0xa5a700 (+0x0c, +0x38..+0x68, +0x138).
struct SubPanelBucket {
    void* m_pData[4]; // 0x20 B
};

class CSubPanelState {
public:
    ~CSubPanelState(); // client.dll:0xa5a700

    void* m_pOwner;              // +0x000
    int32_t m_nMode;             // +0x008 (tested against 3 in 0xc068d0)
    int32_t m_nActiveCount;      // +0x00c (tested against 0 in 0xa5a700)
    void* m_pLinkA;              // +0x010
    void* m_pLinkB;              // +0x018
    void* m_pLinkC;              // +0x020
    void* m_pSelf;               // +0x028 (compared in 0xc068d0)
    void* m_pExchanged;          // +0x030 (xchg in 0xc068d0)
    void* m_pSlots[7];           // +0x038..+0x06f (zeroed in 0xa5a700)
    SubPanelBucket m_aBuckets[6];// +0x070..+0x12f
    void* m_pTail;               // +0x130
    bool m_bActive;              // +0x138 (cleared in 0xa5a700)
};
static_assert(sizeof(CSubPanelState) == 0x140, "CSubPanelState size");

class CDerivedPanelNode : public CBasePanelNode {
public:
    ~CDerivedPanelNode(); // client.dll:0xa4b890

    CSubPanelState m_sub;        // +0x000
    CUtlVector<uint32_t> m_vecA; // +0x140
    CUtlVector<uint32_t> m_vecB; // +0x158
    CUtlVector<uint32_t> m_vecC; // +0x170
};

static_assert(offsetof(CDerivedPanelNode, m_vecA) == 0x140, "m_vecA offset");
static_assert(offsetof(CDerivedPanelNode, m_vecB) == 0x158, "m_vecB offset");
static_assert(offsetof(CDerivedPanelNode, m_vecC) == 0x170, "m_vecC offset");

// client.dll:0xa4b890 (383 B)
CDerivedPanelNode::~CDerivedPanelNode() {
}
