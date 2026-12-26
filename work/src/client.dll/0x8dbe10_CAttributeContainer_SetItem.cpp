// src: RTTI (.?AVCAttributeContainer@@, .?AVC_EconItemView@@); schema (CAttributeContainer 0x140, C_EconItemView 0xd8);
//      public SDK attribute_manager.h CAttributeContainer::SetItem (client.dll:0x8dbe10, 217 B).
#include <stddef.h>
#include <stdint.h>

#include "source2/econ_item_desc_g12.h"
#include "source2/entity_common.h"
#include "source2/tier1/utlrbtree.h"
#include "source2/tier1/utlvector.h"

struct cached_attribute_float_t;
class C_BaseEntity;
class CAttributeManager;

class CEconItemNonSO {
public:
    virtual ~CEconItemNonSO();
};

template <class T>
class CClientNetworkVar {
public:
    const T& operator=(const T& val) {
        if (m_Value != val) {
            m_Value = val;
        }
        return m_Value;
    }
    T m_Value;
};

struct CEconItemAttrVector {
    int32_t m_nSize;             // +0x00
    void* m_pMemory;             // +0x08
    int32_t m_nAllocationCount;  // +0x10
    int32_t m_nGrowSize;         // +0x14
    void* m_pNetworkedElements;  // +0x18
    C_BaseEntity* m_pChainEntity;// +0x20
    void* m_pFieldPath0;         // +0x28
    void* m_pFieldPath1;         // +0x30
    uint16_t m_nPathIndex;       // +0x38
    bool m_bDirty;               // +0x3a
    uint32_t m_nFieldFlags;      // +0x3c
    uint16_t m_nStateFlags;      // +0x40
    bool m_bInited;              // +0x42
};
static_assert(sizeof(CEconItemAttrVector) == 0x48, "CEconItemAttrVector size");

class CClientAttributeList {
public:
    virtual void* Schema_DynamicBinding();
    CEconItemAttrVector m_Attributes; // +0x08
    CAttributeManager* m_pManager;    // +0x50
};
static_assert(sizeof(CClientAttributeList) == 0x58, "CClientAttributeList size");

struct CEconDynamicAttrEntry {
    uint16_t m_nDefIndex;
    uint64_t m_nValue;
};

class CEconDynamicAttrMap {
public:
    void RemoveAll();                                                       // src: client.dll:0x8e5aa0
    void CopyFrom(const CEconDynamicAttrMap* pSrc, void* pFilter = nullptr); // src: client.dll:0x8e5fe0

    CUtlRBTree<CEconDynamicAttrEntry, uint16_t> m_Tree;
};
static_assert(sizeof(CEconDynamicAttrMap) == 0x28, "CEconDynamicAttrMap size");

class CAttributeManager {
public:
    virtual ~CAttributeManager();

    CUtlVector<CHandle<C_BaseEntity>> m_Providers;       // +0x08
    CUtlVector<CHandle<C_BaseEntity>> m_Receivers;       // +0x20
    int32_t m_iReapplyProvisionParity;                   // +0x38
    CHandle<C_BaseEntity> m_hOuter;                      // +0x3c
    bool m_bPreventLoopback;                             // +0x40
    uint32_t m_ProviderType;                             // +0x44
    CUtlVector<cached_attribute_float_t*> m_CachedResults; // +0x48
    int32_t m_iOldReapplyProvisionParity;                // +0x60
};
static_assert(sizeof(CAttributeManager) == 0x68, "CAttributeManager size");

class C_EconItemView {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28();
    virtual void NetworkStateChanged(); // slot 29 (+0xe8)

    void CopyBaseFieldsFrom(const C_EconItemView* pSrc); // src: client.dll:0x931490

    void Invalidate() {
        m_bInitialized = false;
        m_iItemDefinitionIndex = 0;
        m_iItemID = 0;
        if (m_pNonSOEconItem) {
            delete m_pNonSOEconItem;
            m_pNonSOEconItem = nullptr;
        }
    }

    void CopyFrom(const C_EconItemView& src) {
        if (&src != this) {
            CopyBaseFieldsFrom(&src);
            m_NetworkedDynamicAttributes.RemoveAll();
            m_NetworkedDynamicAttributes.CopyFrom(&src.m_NetworkedDynamicAttributes, nullptr);
            if (m_pDescription) {
                delete m_pDescription;
                m_pDescription = nullptr;
            }
        }
        NetworkStateChanged();
    }

    CClientNetworkVar<int32_t> m_iItemDefinitionIndex; // +0x08
    CClientNetworkVar<int32_t> m_iEntityQuality;       // +0x0c
    CClientNetworkVar<int64_t> m_iEntityLevel;         // +0x10
    CClientNetworkVar<int64_t> m_iItemID;              // +0x18
    CClientNetworkVar<int32_t> m_iAccountID;           // +0x20
    CClientNetworkVar<uint32_t> m_iInventoryPosition;  // +0x24
    CEconItemNonSO* m_pNonSOEconItem;                  // +0x28
    CClientNetworkVar<bool> m_bInitialized;            // +0x30
    CClientNetworkVar<int8_t> m_nOverrideStyle;        // +0x31
    bool m_bIsStoreItem;                               // +0x32
    bool m_bIsTradeItem;                               // +0x33
    bool m_bHasComputedAttachedParticles;              // +0x34
    bool m_bHasAttachedParticles;                      // +0x35
    int32_t m_iEntityQuantity;                         // +0x38
    uint32_t m_unClientFlags;                          // +0x3c
    uint32_t m_unOverrideOrigin;                       // +0x40
    IEconItemDescription* m_pDescription;              // +0x48
    const char* m_pszGrayedOutReason;                  // +0x50
    CClientAttributeList m_AttributeList;              // +0x58
    CEconDynamicAttrMap m_NetworkedDynamicAttributes;  // +0xb0
};
static_assert(offsetof(C_EconItemView, m_pNonSOEconItem) == 0x28, "m_pNonSOEconItem");
static_assert(offsetof(C_EconItemView, m_bInitialized) == 0x30, "m_bInitialized");
static_assert(offsetof(C_EconItemView, m_pDescription) == 0x48, "m_pDescription");
static_assert(offsetof(C_EconItemView, m_AttributeList) == 0x58, "m_AttributeList");
static_assert(offsetof(C_EconItemView, m_NetworkedDynamicAttributes) == 0xb0, "m_NetworkedDynamicAttributes");
static_assert(sizeof(C_EconItemView) == 0xd8, "C_EconItemView size");

class CAttributeContainer : public CAttributeManager {
public:
    void SetItem(const C_EconItemView* pItem);

    C_EconItemView m_Item; // +0x68
};
static_assert(sizeof(CAttributeContainer) == 0x140, "CAttributeContainer size");

// client.dll:0x8dbe10 (217 B)
void CAttributeContainer::SetItem(const C_EconItemView* pItem) {
    if (!pItem) {
        m_Item.Invalidate();
    } else {
        m_Item.CopyFrom(*pItem);
    }
}
