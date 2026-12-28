#pragma once
// src: RTTI (.?AVCEconItem@@, .?AVIEconItemInterface@@, .?AVCSharedObject@GCSDK@@,
//            .?AVIEconItemAttributeIterator@@ in client.dll & server.dll);
//      disasm server.dll:0x9972f0 / client.dll:0x8e3650 (IterateAttributes, 475 B x2),
//             client.dll:0x8e2ba0 / server.dll:0x996840 (GetQuality, 71 B x2),
//             client.dll:0x8e3c60 / server.dll:0x9977e0 (BAddToMessage, 192 B x2).
// Canonical Source 2 CEconItem & IEconItemInterface header.

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <string>

#include "econ_style_index.h"

class CUtlBuffer;

class CEconItemDefinition; // econ_item_def.h
class CSOEconItem; // base_gcmessages.pb.h

class CEconItemAttributeDefinition;           // econ_item_attribute.h
class CAttribute_String;                      // econ_gcmessages.pb.h
class CAttribute_ItemDynamicRecipeComponent; // econ_gcmessages.pb.h
class CAttribute_Socket;                      // econ_attribute_socket.h
class Vector;

// public SDK econ_item_interface.h; one overload per attribute type, read off the vtables of the
// CAttributeIterator_GetTypedAttributeValue<> instantiations (server.dll:0xd9bcf8 unsigned int, 0xf95af8 string, 0xf95978 socket).
// The compiler lays overloads out in reverse order: unsigned int is slot 7, Vector slot 1.
class IEconItemAttributeIterator {
public:
    virtual ~IEconItemAttributeIterator() {}

    virtual bool OnIterateAttributeValue(const CEconItemAttributeDefinition* pAttrDef, unsigned int value) { return true; }
    virtual bool OnIterateAttributeValue(const CEconItemAttributeDefinition* pAttrDef, float value) { return true; }
    virtual bool OnIterateAttributeValue(const CEconItemAttributeDefinition* pAttrDef, const uint64_t& value) { return true; }
    virtual bool OnIterateAttributeValue(const CEconItemAttributeDefinition* pAttrDef, const CAttribute_String& value) { return true; }
    virtual bool OnIterateAttributeValue(const CEconItemAttributeDefinition* pAttrDef, const CAttribute_ItemDynamicRecipeComponent& value) { return true; }
    virtual bool OnIterateAttributeValue(const CEconItemAttributeDefinition* pAttrDef, const CAttribute_Socket& value) { return true; }
    virtual bool OnIterateAttributeValue(const CEconItemAttributeDefinition* pAttrDef, const Vector& value) { return true; }
};

class CEconItemCustomData; // econ_item_custom_data.h

typedef uint16_t attrib_definition_index_t; // public SDK econ_item_constants.h

// public SDK econ_item.h
union attribute_data_union_t {
    float asFloat;
    uint32_t asUint32;
    uint8_t* asBlobPointer;
};
static_assert(sizeof(attribute_data_union_t) == 0x08, "attribute_data_union_t size");

class KeyValues;
class CUtlString;
template <class T, class I> class CUtlMemory;
template <class T, class A> class CUtlVector;

// one static attribute of an item definition (public SDK static_attrib_t)
struct CEconItemAttrEntry {
    // public SDK static_attrib_t::BInitFromKV (server.dll:0x9ac2c0 / client.dll:0x9049c0)
    bool BInitFromKV(const char* pszContext, KeyValues* pKVKey, CUtlVector<CUtlString, CUtlMemory<CUtlString, int> >* pVecErrors);

    attrib_definition_index_t m_unDefIndex; // +0x00
    attribute_data_union_t m_Value;         // +0x08
};
static_assert(sizeof(CEconItemAttrEntry) == 0x10, "CEconItemAttrEntry size");

namespace GCSDK {

struct CSOID; // gcsdk_shared_object_cache.h

// Slot order from CEconItem's vtable (server.dll:0xf993d0): 0x9977d0 copies and returns true (slot 3), 0x9979b0 compares item ids
// (slot 4), 0x9979c0 copies (slot 5). Names: public Source SDK 2013 gcsdk/sharedobject.h.
class CSharedObject {
public:
    virtual ~CSharedObject() {}                                      // slot 0 (+0x00)
    virtual int GetTypeID() const = 0;                               // slot 1 (+0x08)
    virtual bool BParseFromMessage(CSOID owner, CUtlBuffer& buf) = 0; // slot 2 (+0x10)
    virtual bool BUpdateFromNetwork(const CSharedObject& objUpdate) = 0; // slot 3 (+0x18)
    virtual bool BIsKeyLess(const CSharedObject& soRHS) const = 0;   // slot 4 (+0x20)
    virtual void Copy(const CSharedObject& soRHS) = 0;               // slot 5 (+0x28)
    virtual void Dump() const = 0;                                   // slot 6 (+0x30)
    virtual bool BAddToMessage(std::string* pOut) const = 0;         // slot 7 (+0x38)
    virtual bool BAddDestroyToMessage(std::string* pOut) const = 0;  // slot 8 (+0x40)

    // src: public SDK gcsdk/sharedobject.h (SharedObjectInfo_t, RegisterFactory); the assert records at server.dll:0xc719b0 and
    //      0xc71b00 name SharedObjectInfo_t, CCompareSharedObject and the sorted vector
    typedef CSharedObject* (*SOCreationFunc_t)();
    struct SharedObjectInfo_t {
        int m_nTypeID;                          // +0x00
        uint32_t m_unFlags;                     // +0x04
        SOCreationFunc_t m_pFactoryFunction;    // +0x08
        const char* m_pchClassName;             // +0x10
        const char* m_pchBuildCacheSubNodeName; // +0x18
        const char* m_pchUpdateNodeName;        // +0x20
        const char* m_pchCreateNodeName;        // +0x28
    };
    class CCompareSharedObject {
    public:
        bool Less(const SharedObjectInfo_t& lhs, const SharedObjectInfo_t& rhs, void* pCtx) { return lhs.m_nTypeID < rhs.m_nTypeID; }
    };

    static void RegisterFactory(int nTypeID, SOCreationFunc_t fnFactory, uint32_t unFlags, const char* pchClassName,
                                const char* pchBuildCacheSubNodeName, const char* pchCreateNodeName,
                                const char* pchUpdateNodeName); // server.dll:0xb519a0 / client.dll:0xa9acd0
    static CSharedObject* Create(int nTypeID);                  // server.dll:0xb51730 / client.dll:0xa9a9e0
};

} // namespace GCSDK

struct EconItemSocketInfo_t; // econ_attribute_socket.h
struct CEconAttrItemID; // server_econ_item_view.h

class IEconItemInterface {
public:
    virtual ~IEconItemInterface() {} // slot 0 (+0x00)
    virtual void v01(); virtual void v02(); virtual void v03();
    virtual bool IsCommodity() const;                                      // slot 4: server.dll:0x99a7e0
    virtual bool IsUsableInCrafting() const;                               // slot 5: server.dll:0x99a980
    virtual void v06(); virtual void v07();
    virtual bool CanBeDeleted() const;                                     // slot 8: server.dll:0x99ac00 guess: name ("cannot delete")
    virtual void v09();
    virtual uint32_t GetExpirationDate() const;                            // slot 10: server.dll:0x99a620
    virtual const CEconItemDefinition* GetItemDefinition() const;          // slot 11 (+0x58)
    virtual uint32_t GetAccountID() const;                                 // slot 12 (+0x60)
    virtual CEconAttrItemID GetID() const;                                 // slot 13 (+0x68) server.dll:0x9da890
    virtual int32_t GetQuality() const;                                    // slot 14 (+0x70)
    virtual style_index_t GetStyle() const;                                // slot 15 (+0x78) as in server_econ_item_view.h; client.dll:0x8e9a27
    virtual uint8_t GetFlags() const;                                      // slot 16 (+0x80) server.dll:0x9d9c80
    virtual int GetOrigin() const;                                         // slot 17 (+0x88) server.dll:0x9d9c70 guess: type
    virtual int GetQuantity() const;                                       // slot 18 (+0x90) server.dll:0x996830
    virtual int GetItemLevel() const;                                      // slot 19 (+0x98) public SDK name
    virtual const char* GetCustomName() const;                             // slot 20 (+0xa0)
    virtual const char* GetCustomDesc() const;                             // slot 21 (+0xa8)
    virtual bool IsStyleUnlocked(style_index_t unStyle) const;             // slot 22 (+0xb0) as in server_econ_item_view.h; client.dll:0x8e9c32 guess: name
    virtual void v23();
    virtual void v24();
    virtual bool GetSocketInfo(EconItemSocketInfo_t* pInfo) const;         // slot 25 (+0xc8) guess: name
    virtual void IterateAttributes(IEconItemAttributeIterator* pIter) const; // slot 26 (+0xd0)
    virtual uint32_t GetInventoryToken() const;                            // slot 27 (+0xd8) server.dll:0x1f3090
};

typedef uint16_t equipped_class_t; // public SDK
typedef uint16_t equipped_slot_t;  // public SDK
enum { INVALID_EQUIPPED_SLOT = 0xffff };

// public SDK econ_item.h CEconItem::EquippedInstance_t
struct EquippedInstance_t {
    EquippedInstance_t() : m_unEquippedClass(0), m_unEquippedSlot(INVALID_EQUIPPED_SLOT) {}
    EquippedInstance_t(equipped_class_t unClass, equipped_slot_t unSlot) : m_unEquippedClass(unClass), m_unEquippedSlot(unSlot) {}

    equipped_class_t m_unEquippedClass; // +0x00
    equipped_slot_t m_unEquippedSlot;   // +0x02
};
static_assert(sizeof(EquippedInstance_t) == 0x04, "EquippedInstance_t size");

// src: member and method names: public Source SDK 2013 econ_item.h. Members identified by the CSOEconItem has-bits that
//      CEconItem::SerializeToProtoBufItem (server.dll:0x997ac0) sets while copying each one.
class CEconItem : public GCSDK::CSharedObject, public IEconItemInterface {
public:
    struct attribute_t {
        attrib_definition_index_t m_unDefinitionIndex; // +0x00
        attribute_data_union_t m_value;                // +0x08
    };

    CEconItem()
        : m_ulID(0), m_ulOriginalID(0), m_unDefIndex(0), m_unStyle(0), m_unQuantity(1), m_pCustomData(nullptr) {
        memset(&m_dirtyBits, 0, sizeof(m_dirtyBits));
    }
    ~CEconItem() override;                       // server.dll:0x9961f0
    CEconItem& operator=(const CEconItem& rhs); // server.dll:0x996640 / client.dll:0x8e29a0

    int GetTypeID() const override;                                                // server.dll:0xa1640
    bool BParseFromMessage(GCSDK::CSOID owner, CUtlBuffer& buf) override;          // server.dll:0x9976c0
    bool BUpdateFromNetwork(const GCSDK::CSharedObject& objUpdate) override;       // server.dll:0x9977d0 / client.dll:0x8e3c50
    bool BIsKeyLess(const GCSDK::CSharedObject& soRHS) const override;             // server.dll:0x9979b0
    void Copy(const GCSDK::CSharedObject& soRHS) override;                         // server.dll:0x9979c0
    void Dump() const override;                                                    // server.dll:0x9979d0
    bool BAddToMessage(std::string* pOut) const override;                          // server.dll:0x9977e0 / client.dll:0x8e3c60
    bool BAddDestroyToMessage(std::string* pOut) const override;                   // server.dll:0x9978a0

    bool IsCommodity() const override;                   // server.dll:0x997150
    bool IsUsableInCrafting() const override;            // server.dll:0x9974d0
    int32_t GetQuality() const override;
    const char* GetCustomName() const override;          // server.dll:0x996890
    bool GetSocketInfo(EconItemSocketInfo_t* pInfo) const override; // server.dll:0x996e70
    const char* GetCustomDesc() const override;          // server.dll:0x996be0
    void IterateAttributes(IEconItemAttributeIterator* pIterator) const override;
    void SerializeToProtoBufItem(CSOEconItem& msg) const; // server.dll:0x997ac0 / client.dll:0x8e3f40
    void DeserializeFromProtoBufItem(const CSOEconItem& msg); // server.dll:0x997e30

    uint64_t GetOriginalID() const { return m_ulOriginalID ? m_ulOriginalID : m_ulID; }
    void SetOriginalID(uint64_t ulOriginalID) {
        if (m_ulID != ulOriginalID) {
            m_ulOriginalID = ulOriginalID;
        }
    }

    int GetDynamicAttributeCountInternal() const; // server.dll:0x9976a0
    const attribute_t& GetDynamicAttributeInternal(int iAttrIndex) const;
    void EnsureCustomDataExists();                // server.dll:0x998150
    attribute_t* FindDynamicAttributeInternal(const CEconItemAttributeDefinition* pAttrDef); // econ_item_dynamic_attribute.h
    attribute_t& AddDynamicAttributeInternal();                                               // econ_item_dynamic_attribute.h
    template <typename T>
    void SetDynamicAttributeValue(const CEconItemAttributeDefinition* pAttrDef, const T& value); // econ_item_dynamic_attribute.h
    void Equip(uint16_t unClass, uint16_t unSlot); // server.dll:0x9969e0 public SDK name
    void CopyAttributesFrom(const CEconItem& source); // server.dll:0x9964b0 guess: name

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
static_assert(offsetof(CEconItem, m_unQuality) == 0x2d, "CEconItem::m_unQuality");
static_assert(offsetof(CEconItem, m_dirtyBits) == 0x31, "CEconItem::m_dirtyBits");
static_assert(offsetof(CEconItem, m_customAttribSingleton) == 0x38, "CEconItem::m_customAttribSingleton");
static_assert(sizeof(CEconItem) == 0x50, "CEconItem size");
