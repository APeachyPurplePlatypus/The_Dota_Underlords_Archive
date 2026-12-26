// src: RTTI (.?AVCEconLootListDefinition@@, .?AVCDACViewRender@@, .?AVCDAC_UI_Shop@@,
//            .?AVCDAC_UI_NotificationContainer@@) in client.dll (build 552)
// r22 batch 1: Priority 1 clean client.dll destructors.
//   client.dll:0x8f8440 (712 B) CEconLootListDefinition::~CEconLootListDefinition
//   client.dll:0x6cee30 (513 B) CDACViewRender::~CDACViewRender
//   client.dll:0x212910 (371 B) CDAC_UI_Shop::~CDAC_UI_Shop
//   client.dll:0x199830 (376 B) CDAC_UI_NotificationContainer::~CDAC_UI_NotificationContainer

#include <stddef.h>
#include <stdint.h>

#include "source2/resource_strong_handle.h"
#include "source2/tier1/utlvector.h"

// --- client.dll:0x8f8440 (712 B) ---
// src: RTTI (.?AVCEconLootListDefinition@@)
struct LootListBucket_t {
    CUtlVector<void*> m_vecEntries;   // +0x00..+0x17
    CUtlVector<void*> m_vecSubLists;  // +0x18..+0x2f
    uint64_t m_nReserved30;           // +0x30
    uint64_t m_nReserved38;           // +0x38
};
static_assert(sizeof(LootListBucket_t) == 0x40, "LootListBucket_t size");

class CEconLootListDefinition {
public:
    CUtlVector<void*> m_vecAdditionalDrops; // +0x08..+0x1f
    LootListBucket_t* m_pBuckets[4];        // +0x20..+0x3f
    uint64_t m_nReserved40;                 // +0x40
    uint64_t m_nReserved48;                 // +0x48
    uint64_t m_nReserved50;                 // +0x50
    uint64_t m_nReserved58;                 // +0x58
    CUtlVector<void*> m_vecItems;           // +0x60..+0x77
    uint64_t m_nReserved78;                 // +0x78
    uint64_t m_nReserved80;                 // +0x80
    CUtlVector<void*> m_vecExtras;          // +0x88..+0x9f
    CUtlVector<void*> m_vecAttributes;      // +0xa0..+0xb7

    virtual ~CEconLootListDefinition();
};
static_assert(offsetof(CEconLootListDefinition, m_vecAdditionalDrops) == 0x08, "m_vecAdditionalDrops");
static_assert(offsetof(CEconLootListDefinition, m_pBuckets) == 0x20, "m_pBuckets");
static_assert(offsetof(CEconLootListDefinition, m_vecItems) == 0x60, "m_vecItems");
static_assert(offsetof(CEconLootListDefinition, m_vecExtras) == 0x88, "m_vecExtras");
static_assert(offsetof(CEconLootListDefinition, m_vecAttributes) == 0xa0, "m_vecAttributes");

CEconLootListDefinition::~CEconLootListDefinition() {
    for (uint32_t i = 0; i < 4; ++i) {
        LootListBucket_t* pBucket = m_pBuckets[i];
        if (pBucket) {
            delete pBucket;
        }
        m_pBuckets[i] = nullptr;
    }
}

// --- client.dll:0x6cee30 (513 B) ---
// src: RTTI (.?AVCDACViewRender@@)
class CViewRenderBase {
public:
    virtual ~CViewRenderBase();
    uint8_t m_BaseState[0x1bd0]; // +0x0008..+0x1bd7 // RULE-EXCEPTION: filler-member, opaque CViewRender base fields
};
static_assert(sizeof(CViewRenderBase) == 0x1bd8, "CViewRenderBase size");

class CDACViewRender : public CViewRenderBase {
public:
    CStrongHandle<InfoForResourceTypeIMaterial2> m_hMat1;    // +0x1bd8
    CStrongHandle<InfoForResourceTypeIMaterial2> m_hMat2;    // +0x1be0
    uint8_t m_State1be8[0x18];                               // +0x1be8..+0x1bff // RULE-EXCEPTION: filler-member, opaque CDACViewRender fields
    CUtlVector<void*> m_vecRenderList;                       // +0x1c00..+0x1c17
    CUtlVectorFixedGrowable<void*, 32> m_vecFixedRenderList; // +0x1c18..

    virtual ~CDACViewRender();
};
static_assert(offsetof(CDACViewRender, m_hMat1) == 0x1bd8, "m_hMat1");
static_assert(offsetof(CDACViewRender, m_hMat2) == 0x1be0, "m_hMat2");
static_assert(offsetof(CDACViewRender, m_vecRenderList) == 0x1c00, "m_vecRenderList");
static_assert(offsetof(CDACViewRender, m_vecFixedRenderList) == 0x1c18, "m_vecFixedRenderList");

CDACViewRender::~CDACViewRender() {}

// --- client.dll:0x212910 (371 B) ---
// src: RTTI (.?AVCDAC_UI_Shop@@)
struct ShopListenerList_t;
struct ShopListenerNode_t {
    ShopListenerNode_t* m_pNext; // +0x00
    ShopListenerNode_t* m_pPrev; // +0x08
    ShopListenerList_t* m_pList; // +0x10

    inline ~ShopListenerNode_t();
};

struct ShopListenerList_t {
    uint64_t m_nReserved00;      // +0x00
    ShopListenerNode_t* m_pHead; // +0x08
};

ShopListenerNode_t::~ShopListenerNode_t() {
    if (m_pList) {
        if (m_pPrev) {
            m_pPrev->m_pNext = m_pNext;
            if (m_pNext) {
                m_pNext->m_pPrev = m_pPrev;
            }
        } else if (m_pList->m_pHead == this) {
            ShopListenerNode_t* pNext = m_pNext;
            m_pList->m_pHead = pNext;
            if (pNext) {
                pNext->m_pPrev = nullptr;
            }
        }
        m_pPrev = nullptr;
        m_pNext = nullptr;
        m_pList = nullptr;
    }
}

class __declspec(novtable) CDACShopSecondaryBase {
public:
    virtual ~CDACShopSecondaryBase() {}
};

class CDACShopPanelBase {
public:
    virtual ~CDACShopPanelBase();
    uint8_t m_BaseState[0x18]; // +0x08..+0x1f // RULE-EXCEPTION: filler-member, opaque base panel fields
};

class CDAC_UI_Shop;
extern CDAC_UI_Shop* g_pDACShopPanel; // src: client.dll:0x1181790

class CDAC_UI_Shop : public CDACShopPanelBase, public CDACShopSecondaryBase {
public:
    uint8_t m_State28[0x108];          // +0x28..+0x12f // RULE-EXCEPTION: filler-member, opaque shop panel fields
    CUtlVector<void*> m_vecItems0;     // +0x130..+0x147
    CUtlVector<void*> m_vecItems1;     // +0x148..+0x15f
    ShopListenerNode_t m_ListenerNode; // +0x160..+0x177

    virtual ~CDAC_UI_Shop();
};
static_assert(offsetof(CDAC_UI_Shop, m_vecItems0) == 0x130, "m_vecItems0");
static_assert(offsetof(CDAC_UI_Shop, m_vecItems1) == 0x148, "m_vecItems1");
static_assert(offsetof(CDAC_UI_Shop, m_ListenerNode) == 0x160, "m_ListenerNode");

CDAC_UI_Shop::~CDAC_UI_Shop() {
    g_pDACShopPanel = nullptr;
}

// --- client.dll:0x199830 (376 B) ---
// src: RTTI (.?AVCDAC_UI_NotificationContainer@@)
class CDACNotifPanelBase {
public:
    virtual ~CDACNotifPanelBase();
};

struct NotifTreeContainer_t {
    uint64_t m_nReserved00;           // +0x00
    CUtlMemory<uint8_t, int> m_Elems; // +0x08..+0x17
    uint64_t m_nState18;              // +0x18

    void RemoveAll(); // src: client.dll:0x1b6f40
    ~NotifTreeContainer_t() {
        RemoveAll();
    }
};

class CDAC_UI_NotificationContainer : public CDACNotifPanelBase {
public:
    uint8_t m_State08[0x20];       // +0x08..+0x27 // RULE-EXCEPTION: filler-member, opaque notification container prefix
    CUtlVector<void*> m_vecItems0; // +0x28..+0x3f
    uint8_t m_State40[0x10];       // +0x40..+0x4f // RULE-EXCEPTION: filler-member, opaque field
    CUtlVector<void*> m_vecItems1; // +0x50..+0x67
    CUtlVector<void*> m_vecItems2; // +0x68..+0x7f
    NotifTreeContainer_t m_Tree;   // +0x80..+0x9f

    virtual ~CDAC_UI_NotificationContainer();
};
static_assert(offsetof(CDAC_UI_NotificationContainer, m_vecItems0) == 0x28, "m_vecItems0");
static_assert(offsetof(CDAC_UI_NotificationContainer, m_vecItems1) == 0x50, "m_vecItems1");
static_assert(offsetof(CDAC_UI_NotificationContainer, m_vecItems2) == 0x68, "m_vecItems2");
static_assert(offsetof(CDAC_UI_NotificationContainer, m_Tree) == 0x80, "m_Tree");

CDAC_UI_NotificationContainer::~CDAC_UI_NotificationContainer() {}

// Force out-of-line emission (non-inline dtors already emitted; also ensure CDACShopSecondaryBase stays live)
void ForceEmitR22a(CEconLootListDefinition* a, CDACViewRender* b, CDAC_UI_Shop* c, CDAC_UI_NotificationContainer* d) {
    a->~CEconLootListDefinition();
    b->~CDACViewRender();
    c->~CDAC_UI_Shop();
    d->~CDAC_UI_NotificationContainer();
}
