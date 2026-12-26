#pragma once
// LEGACY (cl2 2026-11-30): the filler stand-in that was source2/econ_item_schema.h until the class was typed for real.
// Kept only for the recorded sources listed in work/notes/legacy-header-users.md; never include it together with the
// typed header, never add users.
// src: RTTI (.?AVCEconItemSchema@@ in client.dll & server.dll;
//      client.dll:0x6670a0, 0x9080d0, 0x90dd20, 0x91fab0, 0x923a80, 0x8e3090)
// Canonical Source 2 CEconItemSchema header.

#include <stddef.h>
#include <stdint.h>

struct SchemaKeyValues;
struct CEconItemAttributeDefinition;
struct CEconItemDefinition;
class CEconItemView;

class CEconItemPool {
public:
    CEconItemView* GetItemByID(uint32_t unItemID, uint32_t unContext);
};

struct SchemaItemMapNode_t {
    uint32_t m_nDefIndex; // +0x00
    void* m_pItemDef;     // +0x08
    int32_t m_nParent;    // +0x10
};
static_assert(sizeof(SchemaItemMapNode_t) == 0x18, "SchemaItemMapNode_t size");

struct SchemaItemMap_t {
    uint8_t m_OpaqueMapHead[0x30]; // +0x00..+0x30 // RULE-EXCEPTION: filler-member, opaque CUtlHashMapLarge header before elements (+0x30)
    SchemaItemMapNode_t* m_pNodes; // +0x30 (schema +0x50)
    uint8_t m_OpaqueMapMid[0x10];  // +0x38..+0x48 // RULE-EXCEPTION: filler-member, opaque CUtlHashMapLarge allocator fields before m_nMaxIndex (+0x48)
    int32_t m_nMaxIndex;           // +0x48 (schema +0x68)

    int32_t Find(const int32_t& key) const; // src: client.dll:0x9222a0
};
static_assert(offsetof(SchemaItemMap_t, m_pNodes) == 0x30, "SchemaItemMap_t::m_pNodes offset");
static_assert(offsetof(SchemaItemMap_t, m_nMaxIndex) == 0x48, "SchemaItemMap_t::m_nMaxIndex offset");

struct SchemaSymRBNode_t {
    int32_t m_nLeft;   // +0x00
    int32_t m_nRight;  // +0x04
    int32_t m_nParent; // +0x08
    int32_t m_nColor;  // +0x0c
    int64_t m_nKey;    // +0x10
    void* m_pValue;    // +0x18
};
static_assert(sizeof(SchemaSymRBNode_t) == 0x20, "SchemaSymRBNode_t size");

// src: public TF2 econ_item_constants.h econ_tag_handle_t (uint16 there; 4 bytes in this build: CUtlVector element
//      shift 2 in CEconTool_StrangePart::BInitFromKV)
typedef uint32_t econ_tag_handle_t;

class CEconItemSchema {
public:
    virtual ~CEconItemSchema(); // slot 0 (+0x00)
    virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06();
    virtual const char* GetSlotName(int nSlotIndex) const;         // slot 7 (+0x38)
    virtual void* LookupSlotByName(const char* pszSlotName) const; // slot 8 (+0x40)
    virtual void v09(); virtual void v10(); virtual void v11(); virtual void v12();
    virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16();
    virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20();
    virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28();
    virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32();
    virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36();
    virtual void v37(); virtual void v38(); virtual void v39(); virtual void v40();
    virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44();
    virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48();
    virtual void v49(); virtual void v50(); virtual void v51(); virtual void v52();
    virtual void v53(); virtual void v54(); virtual void v55(); virtual void v56();
    virtual void v57(); virtual void v58(); virtual void v59(); virtual void v60();
    virtual void v61();
    // guess: name; slot 62 (+0x1f0): takes the "required_hero" string and returns the 4-byte value stored at
    //        CEconTool_StrangePart +0x48 (server 0x99c4c0)
    virtual int LookupHeroByName(const char* pszHeroName) const;
    virtual void v63(); virtual void v64();
    virtual void v65(); virtual void v66(); virtual void v67(); virtual void v68();
    virtual void v69(); virtual void v70(); virtual void v71();
    virtual void Reset(); // slot 72 (+0x240)
    virtual void v73(); virtual void v74(); virtual void v75();
    virtual bool BInitFromKeyValues(SchemaKeyValues* pKV, void* pErrors); // slot 76 (+0x260)

    CEconItemPool m_ItemPool;            // +0x08
    uint8_t m_OpaquePrefix[0x17];        // +0x09..+0x20 // RULE-EXCEPTION: filler-member, opaque CEconItemSchema prefix before m_mapItems (+0x20)
    SchemaItemMap_t m_mapItems;          // +0x20..+0x70
    uint8_t m_OpaqueGap70[0x0c];         // +0x70..+0x7c // RULE-EXCEPTION: filler-member, opaque schema metadata before m_nReloadCount (+0x7c)
    int32_t m_nReloadCount;              // +0x7c
    SchemaKeyValues* m_pSchemaKV;        // +0x80
    bool m_bOwnsSchemaKV;                // +0x88
    uint8_t m_OpaqueGap89[0x107];        // +0x89..+0x190 // RULE-EXCEPTION: filler-member, opaque schema tables before m_pDefaultItemDefinition (+0x190)
    void* m_pDefaultItemDefinition;      // +0x190
    uint8_t m_OpaqueGap198[0xc8];        // +0x198..+0x260 // RULE-EXCEPTION: filler-member, opaque schema tables before attribute name tree (+0x260)
    SchemaSymRBNode_t* m_pAttrNameNodes; // +0x260
    uint8_t m_OpaqueAttrMeta[0x08];      // +0x268..+0x270 // RULE-EXCEPTION: filler-member, opaque RBTree allocator metadata before root (+0x270)
    int32_t m_nAttrNameRoot;             // +0x270

    // src: public TF2 econ_item_schema.h CEconItemSchema::GetHandleForTag; server.dll:0x9b96c0 (name -> index in the
    //      tag table at +0x488, 4-byte result here)
    econ_tag_handle_t GetHandleForTag(const char* pszTagName);
    void* GetItemDefinition(int32_t iItemIndex);
    const CEconItemDefinition* GetItemDefinition(uint32_t nDefIndex, bool bFallback) const; // src: client.dll:0x914ca0
    bool BInitFromFile(const char* pszFile, const char* pszPathID, void* pErrors);
    void* GetAttributeDefinitionByName(const char* pszName);
    const CEconItemAttributeDefinition* GetAttributeDefinitionByName(const char* pszName) const; // src: client.dll:0x914f60
};
static_assert(offsetof(CEconItemSchema, m_mapItems) == 0x20, "m_mapItems offset");
static_assert(offsetof(CEconItemSchema, m_nReloadCount) == 0x7c, "m_nReloadCount offset");
static_assert(offsetof(CEconItemSchema, m_pSchemaKV) == 0x80, "m_pSchemaKV offset");
static_assert(offsetof(CEconItemSchema, m_pDefaultItemDefinition) == 0x190, "m_pDefaultItemDefinition offset");
static_assert(offsetof(CEconItemSchema, m_pAttrNameNodes) == 0x260, "m_pAttrNameNodes offset");
static_assert(offsetof(CEconItemSchema, m_nAttrNameRoot) == 0x270, "m_nAttrNameRoot offset");
