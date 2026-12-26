#pragma once
// src: RTTI (.?AVCEconItemView@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CEconItemView 0xd8 [17 fields], base IEconItemInterface);
//      disasm (server.dll:0x9c71c0, 0x9c7350, 0x9c7410, 0x9c74e0, 0x9c7560, 0x9c7620,
//              0x9c8570, 0x9c8640, 0x9c8720, 0x9d7a30).
// Standalone Source 2 server CEconItemView header (econ_item_view.h).

#include <stddef.h>
#include <stdint.h>

#include "econ_style_index.h"

struct CEconAttrItemID {
    uint64_t m_ulID;
    CEconAttrItemID() : m_ulID(0) {}
    CEconAttrItemID(uint64_t ulID) : m_ulID(ulID) {}
};
static_assert(sizeof(CEconAttrItemID) == 8, "CEconAttrItemID size");

class IEconAttrSOCPrimary {
public:
    virtual ~IEconAttrSOCPrimary();
};

class IEconAttrItemInterface {
public:
    virtual void Ei0();  virtual void Ei1();  virtual void Ei2();  virtual void Ei3();
    virtual void Ei4();  virtual void Ei5();  virtual void Ei6();  virtual void Ei7();
    virtual void Ei8();  virtual void Ei9();  virtual void Ei10(); virtual void Ei11();
    virtual void Ei12(); virtual void Ei13();
    virtual int32_t GetQuality();                      // slot 14 (+0x70)
    virtual style_index_t GetStyle() const;            // slot 15 (+0x78): called by CEconItemView::GetStyle, server.dll:0x9c7324
    virtual bool IsUntradable();                       // slot 16 (+0x80)
    virtual int32_t GetInventoryPos();                 // slot 17 (+0x88)
    virtual int32_t GetQuantity();                     // slot 18 (+0x90)
    virtual void Ei19();
    virtual uint32_t GetOrigin();                      // slot 20 (+0xa0)
    virtual uint32_t GetCustomDescFlags();             // slot 21 (+0xa8)
    virtual void Ei22();
    virtual bool IsInUse();                            // slot 23 (+0xb8)
    virtual bool IsEquippedForClass(int32_t nClass);   // slot 24 (+0xc0)
    virtual bool MatchesPredicate(const void* pPred);  // slot 25 (+0xc8)
    virtual void IterateAttributes(class IEconItemAttributeIterator* pIterator) const; // slot 26 (+0xd0)
    virtual uint32_t GetFlags();                       // slot 27 (+0xd8)
};

class CEconAttrSOCData : public IEconAttrSOCPrimary, public IEconAttrItemInterface {
};

class CEconAttrInventoryCache;

class IEconAttrInventoryMgr {
public:
    virtual void Im0();  virtual void Im1();  virtual void Im2();  virtual void Im3();
    virtual void Im4();  virtual void Im5();  virtual void Im6();  virtual void Im7();
    virtual void Im8();  virtual void Im9();  virtual void Im10(); virtual void Im11();
    virtual void Im12(); virtual void Im13(); virtual void Im14(); virtual void Im15();
    virtual void Im16(); virtual void Im17(); virtual void Im18(); virtual void Im19();
    virtual void Im20(); virtual void Im21(); virtual void Im22(); virtual void Im23();
    virtual void Im24(); virtual void Im25(); virtual void Im26(); virtual void Im27();
    virtual void Im28(); virtual void Im29(); virtual void Im30(); virtual void Im31();
    virtual void Im32(); virtual void Im33(); virtual void Im34(); virtual void Im35();
    virtual void Im36(); virtual void Im37(); virtual void Im38(); virtual void Im39();
    virtual CEconAttrInventoryCache* FindCache(uint32_t unAccountID, bool bCreate); // slot 40 (+0x140)
};

extern IEconAttrInventoryMgr g_EconAttrInventoryMgr; // src: server.dll:0x11ef880

CEconAttrSOCData* Server_EconAttrFindItemByID(CEconAttrInventoryCache* pCache, uint64_t ulItemID); // src: server.dll:0x99c270

// src: public SDK 2013 econ_item_inventory.h InventoryManager(); every caller goes through the vtable (server.dll:0x9c7b3b)
inline IEconAttrInventoryMgr* InventoryManager() { return &g_EconAttrInventoryMgr; }

// ---- CEconItemView (schema server.dll.json: sizeof 0xd8, 17 fields, base IEconItemInterface) ----
class CEconItemView {
public:
    CEconItemView(); // server.dll:0x9c6920

    virtual void Iv0();
    virtual ~CEconItemView(); // slot 1 (+0x08): deleted through it in CPlayerInventory::RemoveItem, server.dll:0x99bff5
    virtual void Iv2();   virtual void Iv3();
    virtual void Iv4();  virtual void Iv5();  virtual void Iv6();  virtual void Iv7();
    virtual void Iv8();  virtual void Iv9();  virtual void Iv10();
    virtual const class CEconItemDefinition* GetItemDefinition() const; // slot 11 (+0x58): client.dll:0x8f49ab, compared by its definition index
    virtual void Iv12();
    virtual CEconAttrItemID GetItemID() const; // slot 13 (+0x68)
    virtual void Iv14();
    virtual style_index_t GetStyle() const;    // slot 15 (+0x78): server.dll:0x9c72a0
    virtual void Iv16();
    virtual int32_t GetItemDefIndex() const;   // slot 17 (+0x88)
    virtual void Iv18(); virtual void Iv19(); virtual void Iv20(); virtual void Iv21();
    virtual bool IsStyleUnlocked(style_index_t unStyle) const; // slot 22 (+0xb0): server.dll:0x9c7f30 guess: name
    virtual void Iv23(); virtual void Iv24(); virtual void Iv25();
    virtual void IterateAttributes(class IEconItemAttributeIterator* pIterator) const; // slot 26 (+0xd0): server.dll:0x9c7a20
    virtual void Iv27(); virtual void Iv28();
    virtual void NetworkStateChanged(); // src: guess - slot 29, NetworkVar_m_Item forwards to owner slot 3
    void RefreshAttributeCache(); // src: guess - server.dll:0x9c8100, rebuilds +0xb0 and invalidates attached particles

    // public SDK econ_item_view.h; the list is stored opaque below because econ_item_attribute.h needs the entity headers
    const class CAttributeList* GetAttributeList() const {
        return static_cast<const CAttributeList*>(static_cast<const void*>(m_AttributeList));
    }
    CEconAttrSOCData* GetSOCData() const; // public SDK name; defined below
    const class CDACItemDefinition* GetStaticData() const; // public TF2 name; inline (econ_item_view_styles.h)
    const char* GetPlayerDisplayModel(int iClass) const;   // server.dll:0x9c7cd0 (296 B) public TF2 name
    int GetSkin() const;                                   // server.dll:0x9c7e00 (290 B) public TF2 name
    int32_t GetEntityQuality() const;                  // server.dll:0x9c71c0 (220 B)
    bool IsItemUntradable() const;                     // server.dll:0x9c7350 (192 B)
    int32_t GetItemInventoryPos() const;               // server.dll:0x9c7410 (195 B)
    int32_t GetItemQuantity() const;                   // server.dll:0x9c74e0 (127 B)
    uint32_t GetItemOrigin() const;                    // server.dll:0x9c7560 (192 B)
    uint32_t GetItemCustomDescFlags() const;           // server.dll:0x9c7620 (192 B)
    bool IsItemInUse() const;                          // server.dll:0x9c8570 (202 B)
    bool IsItemEquippedForClass(int32_t nClass) const; // server.dll:0x9c8640 (220 B)
    bool CheckItemPredicate(const void* pPred) const;  // server.dll:0x9c8720 (212 B)
    uint32_t GetItemFlags() const;                     // server.dll:0x9d7a30 (192 B)

    int32_t m_iItemDefinitionIndex;         // +0x08
    int32_t m_iEntityQuality;               // +0x0c
    int64_t m_iEntityLevel;                 // +0x10
    int64_t m_iItemID;                      // +0x18
    int32_t m_iAccountID;                   // +0x20
    uint32_t m_iInventoryPosition;          // +0x24
    CEconAttrSOCData* m_pSOCData;           // +0x28 (non-schema cached SOC pointer before m_bInitialized)
    bool m_bInitialized;                    // +0x30
    style_index_t m_nOverrideStyle;                // +0x31
    bool m_bIsStoreItem;                    // +0x32
    bool m_bIsTradeItem;                    // +0x33
    bool m_bHasComputedAttachedParticles;   // +0x34
    bool m_bHasAttachedParticles;           // +0x35
    uint8_t m_nAlign36[2];                  // +0x36..+0x38
    int32_t m_iEntityQuantity;              // +0x38
    uint32_t m_unClientFlags;               // +0x3c
    uint32_t m_unOverrideOrigin;            // +0x40
    uint8_t m_OpaqueOrigin44[0x0c];         // +0x44..+0x50 // RULE-EXCEPTION: filler-member, opaque non-networked CEconItemView fields between m_unOverrideOrigin (+0x40) and m_pszGrayedOutReason (+0x50)
    const char* m_pszGrayedOutReason;       // +0x50
    uint8_t m_AttributeList[0x80];          // +0x58..+0xd8 // RULE-EXCEPTION: filler-member, opaque CAttributeList subobject (128 B)
};
static_assert(offsetof(CEconItemView, m_iItemDefinitionIndex) == 0x08, "CEconItemView::m_iItemDefinitionIndex");
static_assert(offsetof(CEconItemView, m_iEntityQuality) == 0x0c, "CEconItemView::m_iEntityQuality");
static_assert(offsetof(CEconItemView, m_iEntityLevel) == 0x10, "CEconItemView::m_iEntityLevel");
static_assert(offsetof(CEconItemView, m_iItemID) == 0x18, "CEconItemView::m_iItemID");
static_assert(offsetof(CEconItemView, m_iAccountID) == 0x20, "CEconItemView::m_iAccountID");
static_assert(offsetof(CEconItemView, m_iInventoryPosition) == 0x24, "CEconItemView::m_iInventoryPosition");
static_assert(offsetof(CEconItemView, m_pSOCData) == 0x28, "CEconItemView::m_pSOCData");
static_assert(offsetof(CEconItemView, m_bInitialized) == 0x30, "CEconItemView::m_bInitialized");
static_assert(offsetof(CEconItemView, m_nOverrideStyle) == 0x31, "CEconItemView::m_nOverrideStyle");
static_assert(offsetof(CEconItemView, m_bIsStoreItem) == 0x32, "CEconItemView::m_bIsStoreItem");
static_assert(offsetof(CEconItemView, m_bIsTradeItem) == 0x33, "CEconItemView::m_bIsTradeItem");
static_assert(offsetof(CEconItemView, m_bHasComputedAttachedParticles) == 0x34, "CEconItemView::m_bHasComputedAttachedParticles");
static_assert(offsetof(CEconItemView, m_bHasAttachedParticles) == 0x35, "CEconItemView::m_bHasAttachedParticles");
static_assert(offsetof(CEconItemView, m_iEntityQuantity) == 0x38, "CEconItemView::m_iEntityQuantity");
static_assert(offsetof(CEconItemView, m_unClientFlags) == 0x3c, "CEconItemView::m_unClientFlags");
static_assert(offsetof(CEconItemView, m_unOverrideOrigin) == 0x40, "CEconItemView::m_unOverrideOrigin");
static_assert(offsetof(CEconItemView, m_pszGrayedOutReason) == 0x50, "CEconItemView::m_pszGrayedOutReason");
static_assert(offsetof(CEconItemView, m_AttributeList) == 0x58, "CEconItemView::m_AttributeList");
static_assert(sizeof(CEconItemView) == 0xd8, "CEconItemView size");

inline CEconAttrSOCData* CEconItemView::GetSOCData() const {
    if (m_pSOCData) {
        return m_pSOCData;
    }
    CEconAttrInventoryCache* pInventory = InventoryManager()->FindCache(m_iAccountID, true);
    if (pInventory) {
        return Server_EconAttrFindItemByID(pInventory, GetItemID().m_ulID);
    }
    return nullptr;
}
