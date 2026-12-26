// src: RTTI (.?AVC_EconItemView@@, .?AVCEconItem@@); schema (C_EconItemView 0xd8);
//      caller CAttributeContainer::SetItem (client.dll:0x8dbe10), callee CEconItem::operator= (0x8e29a0),
//      CClientAttributeList::CopyFrom (0x934050); disasm client.dll:0x931490..0x9315da (330 B, 3 chunks).
// src: guess - C_EconItemView::CopyBaseFieldsFrom (copies networked/local fields, deep-copies m_pNonSOEconItem, tail-calls attribute list copy).

#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "source2/econ_item_desc_g12.h"
#include "source2/econ_style_index.h"
#include "source2/entity_common.h"
#include "source2/tier1/utlrbtree.h"

class C_BaseEntity;
class CAttributeManager;
struct CEconItemCustomData;

namespace GCSDK {
class CSharedObject {
public:
    virtual ~CSharedObject();
};
} // namespace GCSDK

class IEconItemInterface {
public:
    virtual ~IEconItemInterface();
};

struct EquippedInstance_t {
    EquippedInstance_t() : m_unEquippedClass(0), m_unEquippedSlot(0xffff) {}
    uint16_t m_unEquippedClass; // +0x00
    uint16_t m_unEquippedSlot;  // +0x02
};
static_assert(sizeof(EquippedInstance_t) == 0x04, "EquippedInstance_t size");

class CEconItem : public GCSDK::CSharedObject, public IEconItemInterface {
public:
    struct attribute_t {
        uint16_t m_unDefinitionIndex; // +0x00
        uint64_t m_value;             // +0x08
    };

    CEconItem(const CEconItem& rhs)
        : m_ulID(0), m_ulOriginalID(0), m_unDefIndex(0), m_unStyle(0), m_unQuantity(1), m_pCustomData(nullptr) {
        memset(&m_dirtyBits, 0, sizeof(m_dirtyBits));
        *this = rhs;
    }
    ~CEconItem() override;
    CEconItem& operator=(const CEconItem& rhs); // src: client.dll:0x8e29a0

    uint64_t m_ulID;                             // +0x10
    uint64_t m_ulOriginalID;                     // +0x18
    uint32_t m_unAccountID;                      // +0x20
    uint32_t m_unInventory;                      // +0x24
    uint32_t m_unDefIndex;                       // +0x28
    uint8_t m_unLevel;                           // +0x2c
    uint8_t m_unQuality;                         // +0x2d
    uint8_t m_unFlags;                           // +0x2e
    uint8_t m_unOrigin;                          // +0x2f
    uint8_t m_unStyle;                           // +0x30
    struct dirty_bits_t {
        uint8_t m_bHasEquipSingleton : 1;
        uint8_t m_bHasAttribSingleton : 1;
    } m_dirtyBits;                               // +0x31
    EquippedInstance_t m_equipInstanceSingleton; // +0x32
    uint16_t m_unQuantity;                       // +0x36
    attribute_t m_customAttribSingleton;         // +0x38
    CEconItemCustomData* m_pCustomData;          // +0x48
};
static_assert(sizeof(CEconItem) == 0x50, "CEconItem size");

struct item_definition_index_t {
    int32_t m_nValue;
    item_definition_index_t(int32_t v = 0) : m_nValue(v) {}
    bool operator!=(item_definition_index_t rhs) const { return rhs.m_nValue != m_nValue; }
};
static_assert(sizeof(item_definition_index_t) == 4, "item_definition_index_t size");

struct itemid_t {
    uint64_t m_ulID;
    itemid_t(uint64_t v = 0) : m_ulID(v) {}
    bool operator!=(itemid_t rhs) const { return rhs.m_ulID != m_ulID; }
};
static_assert(sizeof(itemid_t) == 8, "itemid_t size");

inline bool operator!=(style_index_t a, style_index_t b) {
    return b.m_unStyle != a.m_unStyle;
}

template <class T>
class CClientNetworkVar {
public:
    const T& operator=(T val) {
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
    void CopyFrom(const CClientAttributeList& src); // src: client.dll:0x934050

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
    CUtlRBTree<CEconDynamicAttrEntry, uint16_t> m_Tree;
};
static_assert(sizeof(CEconDynamicAttrMap) == 0x28, "CEconDynamicAttrMap size");

class C_EconItemView {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12();
    virtual itemid_t GetItemID() const; // slot 13 (+0x68)

    void CopyBaseFieldsFrom(const C_EconItemView* pSrc); // src: client.dll:0x931490

    CClientNetworkVar<item_definition_index_t> m_iItemDefinitionIndex; // +0x08
    CClientNetworkVar<int32_t> m_iEntityQuality;                       // +0x0c
    CClientNetworkVar<int32_t> m_iEntityLevel;                         // +0x10
    CClientNetworkVar<itemid_t> m_iItemID;                             // +0x18
    CClientNetworkVar<int32_t> m_iAccountID;                           // +0x20
    CClientNetworkVar<uint32_t> m_iInventoryPosition;                  // +0x24
    CEconItem* m_pNonSOEconItem;                                       // +0x28
    CClientNetworkVar<bool> m_bInitialized;                            // +0x30
    CClientNetworkVar<style_index_t> m_nOverrideStyle;                 // +0x31
    bool m_bIsStoreItem;                                               // +0x32
    bool m_bIsTradeItem;                                               // +0x33
    bool m_bHasComputedAttachedParticles;                              // +0x34
    bool m_bHasAttachedParticles;                                      // +0x35
    int32_t m_iEntityQuantity;                                         // +0x38
    uint8_t m_unClientFlags;                                           // +0x3c
    uint32_t m_unOverrideOrigin;                                       // +0x40
    IEconItemDescription* m_pDescription;                              // +0x48
    const char* m_pszGrayedOutReason;                                  // +0x50
    CClientAttributeList m_AttributeList;                              // +0x58
    CEconDynamicAttrMap m_NetworkedDynamicAttributes;                  // +0xb0
};
static_assert(offsetof(C_EconItemView, m_iItemID) == 0x18, "m_iItemID");
static_assert(offsetof(C_EconItemView, m_pNonSOEconItem) == 0x28, "m_pNonSOEconItem");
static_assert(offsetof(C_EconItemView, m_bInitialized) == 0x30, "m_bInitialized");
static_assert(offsetof(C_EconItemView, m_unClientFlags) == 0x3c, "m_unClientFlags");
static_assert(offsetof(C_EconItemView, m_unOverrideOrigin) == 0x40, "m_unOverrideOrigin");
static_assert(offsetof(C_EconItemView, m_AttributeList) == 0x58, "m_AttributeList");
static_assert(sizeof(C_EconItemView) == 0xd8, "C_EconItemView size");

// client.dll:0x931490..0x9315da (330 B, 3 chunks)
void C_EconItemView::CopyBaseFieldsFrom(const C_EconItemView* pSrc) {
    m_iItemDefinitionIndex = pSrc->m_iItemDefinitionIndex.m_Value;
    m_iEntityQuality = pSrc->m_iEntityQuality.m_Value;
    m_iEntityLevel = pSrc->m_iEntityLevel.m_Value;
    m_iItemID = pSrc->GetItemID();
    m_iInventoryPosition = pSrc->m_iInventoryPosition.m_Value;
    m_bInitialized = pSrc->m_bInitialized.m_Value;
    m_iAccountID = pSrc->m_iAccountID.m_Value;
    m_nOverrideStyle = pSrc->m_nOverrideStyle.m_Value;

    m_bHasComputedAttachedParticles = pSrc->m_bHasComputedAttachedParticles;
    m_bHasAttachedParticles = pSrc->m_bHasAttachedParticles;
    m_bIsTradeItem = pSrc->m_bIsTradeItem;
    m_iEntityQuantity = pSrc->m_iEntityQuantity;
    m_unClientFlags = pSrc->m_unClientFlags;
    m_unOverrideOrigin = pSrc->m_unOverrideOrigin;

    if (m_pNonSOEconItem) {
        delete m_pNonSOEconItem;
        m_pNonSOEconItem = nullptr;
    }
    if (pSrc->m_pNonSOEconItem) {
        m_pNonSOEconItem = new CEconItem(*pSrc->m_pNonSOEconItem);
    }
    m_AttributeList.CopyFrom(pSrc->m_AttributeList);
}
