// src: RTTI (.?AVCEconItem@@, .?AVIEconItemInterface@@, .?AVCSharedObject@GCSDK@@,
//      .?AVISchemaAttributeType@@)
// client.dll r46 (build 552):
//   0x8e2530 (288 B) - CEconItem::??_G (mirrors source2/econ_item_attributes.h RBTree layout)

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>
#include "source2/tier1/utlmemory.h"

void operator delete(void* pMem, size_t nSize) noexcept; // src: client.dll:0xacbeb0

class ISchemaAttributeType {
public:
    virtual void v00() = 0; virtual void v01() = 0; virtual void v02() = 0; virtual void v03() = 0;
    virtual void v04() = 0; virtual void v05() = 0; virtual void v06() = 0; virtual void v07() = 0;
    virtual void UnloadByteAttributedValue(void* pVal) const = 0; // slot 8 (+0x40)
};

struct CEconItemAttrDef {
    virtual ~CEconItemAttrDef();
    void* m_pSchemaRef;
    ISchemaAttributeType* m_pAttrType;
};
static_assert(offsetof(CEconItemAttrDef, m_pAttrType) == 0x10, "CEconItemAttrDef::m_pAttrType");

struct CEconAttrMapNode {
    int32_t m_Left;
    int32_t m_Right;
    int32_t m_Parent;
    int32_t m_Tag;
    int32_t m_Key;
    uint32_t m_nAlign14;
    CEconItemAttrDef m_Def;
    uint8_t m_OpaqueAttrRest[0x48]; // +0x30..+0x78 // RULE-EXCEPTION: filler-member, opaque attr def tail
};
static_assert(sizeof(CEconAttrMapNode) == 0x78, "CEconAttrMapNode size");

struct CEconAttrRBTree {
    CUtlMemory<CEconAttrMapNode, int> m_Elements;
    int32_t m_Root;
    int32_t m_NumElements;
    int32_t m_FirstFree;
    int32_t m_LastAlloc;

    int32_t LeftChild(int32_t i) const { return (i != -1) ? m_Elements[i].m_Left : -1; }
    int32_t RightChild(int32_t i) const { return (i != -1) ? m_Elements[i].m_Right : -1; }

    int32_t Find(const int32_t& key) const {
        int32_t cur = m_Root;
        while (cur != -1) {
            if (key < m_Elements[cur].m_Key) {
                cur = LeftChild(cur);
            } else if (key > m_Elements[cur].m_Key) {
                cur = RightChild(cur);
            } else {
                break;
            }
        }
        return cur;
    }

    bool IsValidIndex(int32_t i) const {
        if (!m_Elements.IsIdxValid(i)) {
            return false;
        }
        if (i > m_LastAlloc) {
            return false;
        }
        return LeftChild(i) != i;
    }

    const CEconItemAttrDef& Element(int32_t i) const {
        return m_Elements[i].m_Def;
    }
};
static_assert(offsetof(CEconAttrRBTree, m_Root) == 0x10, "CEconAttrRBTree::m_Root");
static_assert(offsetof(CEconAttrRBTree, m_LastAlloc) == 0x1c, "CEconAttrRBTree::m_LastAlloc");

struct CEconAttrSchema {
    uint8_t m_OpaqueSchemaHead[0x1a8]; // +0x00..+0x1a8 // RULE-EXCEPTION: filler-member, opaque schema prefix
    CEconAttrRBTree m_mapAttributes;   // +0x1a8

    const CEconItemAttrDef* GetAttributeDefinition(int32_t nDefIndex) const {
        int32_t cur = m_mapAttributes.Find(nDefIndex);
        if (m_mapAttributes.IsValidIndex(cur)) {
            return &m_mapAttributes.Element(cur);
        }
        return nullptr;
    }
};
static_assert(offsetof(CEconAttrSchema, m_mapAttributes) == 0x1a8, "CEconAttrSchema::m_mapAttributes");

CEconAttrSchema* GetEconItemAttrSchema(); // src: client.dll:0x918b80

struct CEconItemCustomData {
    uint8_t m_Opaque00[0x38]; // +0x00..+0x38 // RULE-EXCEPTION: filler-member, opaque custom attr data
    ~CEconItemCustomData();   // src: client.dll:0x8e2650
};
static_assert(sizeof(CEconItemCustomData) == 0x38, "CEconItemCustomData size");

namespace GCSDK {
class CSharedObject {
public:
    virtual ~CSharedObject() {}
};
} // namespace GCSDK

class IEconItemInterface {
public:
    virtual ~IEconItemInterface() {}
};

class CEconItem : public GCSDK::CSharedObject, public IEconItemInterface {
public:
    virtual ~CEconItem();

    uint8_t m_Opaque10[0x21];       // +0x10..+0x31 // RULE-EXCEPTION: filler-member, opaque item fields
    uint8_t m_unAttrFlags;          // +0x31
    uint8_t m_Opaque32[0x06];       // +0x32..+0x38 // RULE-EXCEPTION: filler-member, alignment
    uint16_t m_unDefIndex;          // +0x38
    uint8_t m_Opaque3a[0x06];       // +0x3a..+0x40 // RULE-EXCEPTION: filler-member, alignment
    uint64_t m_Value;               // +0x40
    CEconItemCustomData* m_pCustom; // +0x48
};
static_assert(offsetof(CEconItem, m_unAttrFlags) == 0x31, "m_unAttrFlags");
static_assert(offsetof(CEconItem, m_unDefIndex) == 0x38, "m_unDefIndex");
static_assert(offsetof(CEconItem, m_Value) == 0x40, "m_Value");
static_assert(offsetof(CEconItem, m_pCustom) == 0x48, "m_pCustom");
static_assert(sizeof(CEconItem) == 0x50, "CEconItem size");

CEconItem::~CEconItem() {
    if (m_unAttrFlags & 2) {
        CEconAttrSchema* pSchema = GetEconItemAttrSchema();
        const CEconItemAttrDef* pAttrDef = pSchema->GetAttributeDefinition(m_unDefIndex);
        pAttrDef->m_pAttrType->UnloadByteAttributedValue(&m_Value);
    }
    if (m_pCustom) {
        delete m_pCustom;
    }
}
