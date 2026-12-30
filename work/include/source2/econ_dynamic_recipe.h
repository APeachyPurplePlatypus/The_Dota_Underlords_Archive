#pragma once
// src: RTTI (.?AVCEconTool_ItemDynamicRecipe@@, .?AVIEconTool@@,
//            .?AVCRecipeComponentMatchingIterator@@, .?AVCEconItemSpecificAttributeIterator@@,
//            .?AVIEconItemAttributeIterator@@ in client.dll & server.dll)
// Canonical Source 2 CEconTool_ItemDynamicRecipe header
// (reads econ_item.h & tier0_memalloc.h read-only).

#include <stddef.h>
#include <stdint.h>

#include "econ_item.h"
#include "tier0_memalloc.h"
#include "econ_item_tools.h"
#include "econ_recipe_utlvector.h"
#include "utlbuffer_char_ops_g17.h" // OwnedMemPair16_t


class CEconItemSpecificAttributeIterator : public IEconItemAttributeIterator {};

class CRecipeComponentMatchingIterator : public CEconItemSpecificAttributeIterator {
public:
    const IEconItemInterface* m_pItem;   // +0x08
    void* m_pArg;                        // +0x10
    bool m_bFlag18;                      // +0x18
    CRecipeUtlVector<void*> m_vecA;      // +0x20..+0x38
    CRecipeUtlVector<void*> m_vecB;      // +0x38..+0x50
    void* m_pField50;                    // +0x50
    int32_t m_nField58;                  // +0x58

    CRecipeComponentMatchingIterator(const IEconItemInterface* pItem, void* pArg)
        : m_pItem(pItem),
          m_pArg(pArg),
          m_bFlag18(true),
          m_vecA(),
          m_vecB(),
          m_pField50(nullptr),
          m_nField58(0) {}

    virtual void OnIterate();
};
static_assert(offsetof(CRecipeComponentMatchingIterator, m_bFlag18) == 0x18, "CRecipeComponentMatchingIterator::m_bFlag18");
static_assert(offsetof(CRecipeComponentMatchingIterator, m_vecA) == 0x20, "CRecipeComponentMatchingIterator::m_vecA");
static_assert(offsetof(CRecipeComponentMatchingIterator, m_vecB) == 0x38, "CRecipeComponentMatchingIterator::m_vecB");
static_assert(offsetof(CRecipeComponentMatchingIterator, m_nField58) == 0x58, "CRecipeComponentMatchingIterator::m_nField58");
static_assert(sizeof(CRecipeComponentMatchingIterator) == 0x60, "CRecipeComponentMatchingIterator size");

// IEconTool: real layout and virtuals in econ_item_tools.h (i13, 2026-11-28).

// src: RTTI .?AVCEconTool_ItemDynamicRecipe@@; members from BInitFromKV (server 0x9c4580, client 0x91c960):
//      str "static_recipe", "disable_delete", "context_menu_prompt", "context_menu_confirm",
//      "context_menu_confirm_title"; +0x68 is filled by the "components" parser (server 0x9c47a0) with pointers to
//      the polymorphic component objects (RTTI .?AVCDynamicRecipeComponentSpecificItem@CEconTool_ItemDynamicRecipe@@).
class CEconTool_ItemDynamicRecipe : public IEconTool {
public:
    // guess: name from public TF2 econ_item_tools.h (CEconTool_ItemDynamicRecipe::CBaseRecipeComponent, the base of
    //        the nested component classes); only pointers to it are used here
    class CBaseRecipeComponent;
    class CDynamicRecipeComponentLootList; // src: RTTI (nested name)
    class CDynamicRecipeComponentSpecificItem;
    class CDynamicRecipeComponentSpecificItemFromLootList;

    ~CEconTool_ItemDynamicRecipe() override;                                          // src: server.dll:0x9c4310 / client.dll:0x91c6f0
    bool BInitFromKV(KeyValues* pKVDef, CUtlVector<CUtlString>* pVecErrors) override; // src: server.dll:0x9c4580
    bool IsValid() const override;                                                    // src: server.dll:0x9c28b0 / client.dll:0x91ac90 (slot 5 / client slot 7)
    bool BItemMatches(const IEconItemInterface* pItem, void* pArg) const;

    bool m_bStaticRecipe;                           // +0x48 guess: name; str "static_recipe"
    bool m_bDisableDelete;                          // +0x49 guess: name; str "disable_delete"
    CUtlSymbolLarge m_pszContextMenuPrompt;         // +0x50 guess: name; str "context_menu_prompt"
    CUtlSymbolLarge m_pszContextMenuConfirm;        // +0x58 guess: name; str "context_menu_confirm"
    CUtlSymbolLarge m_pszContextMenuConfirmTitle;   // +0x60 guess: name; str "context_menu_confirm_title"
    CUtlVector<CBaseRecipeComponent*> m_vecComponents; // +0x68 guess: name; str "components"
    mutable CUtlVector<CUtlString> m_vecErrors;        // +0x80 guess: name; validation errors populated in IsValid() (server.dll:0x9c28cb, dtor 0x9c4405)
    CUtlVector<void*> m_vecCachedComponents;           // +0x98 guess: name; freed in dtor server.dll:0x9c4393, sizeof 0xb0 in 0x9c2889
};
static_assert(offsetof(CEconTool_ItemDynamicRecipe, m_bDisableDelete) == 0x49, "CEconTool_ItemDynamicRecipe::m_bDisableDelete");
static_assert(offsetof(CEconTool_ItemDynamicRecipe, m_pszContextMenuPrompt) == 0x50, "CEconTool_ItemDynamicRecipe::m_pszContextMenuPrompt");
static_assert(offsetof(CEconTool_ItemDynamicRecipe, m_vecComponents) == 0x68, "CEconTool_ItemDynamicRecipe::m_vecComponents");
static_assert(offsetof(CEconTool_ItemDynamicRecipe, m_vecErrors) == 0x80, "CEconTool_ItemDynamicRecipe::m_vecErrors");
static_assert(sizeof(CEconTool_ItemDynamicRecipe) == 0xb0, "CEconTool_ItemDynamicRecipe size");

class CAttribute_ItemDynamicRecipeComponent; // econ_gcmessages.pb.h

// src: RTTI .?AVCBaseRecipeComponent@CEconTool_ItemDynamicRecipe@@ (vtable server.dll:0xf96d68); guess: the method names
class CEconTool_ItemDynamicRecipe::CBaseRecipeComponent {
public:
    virtual ~CBaseRecipeComponent();
    virtual bool BInitFromKV(KeyValues* pKVComponent, CUtlVector<CUtlString>* pVecErrors, CEconTool_ItemDynamicRecipe* pTool); // slot 1
    virtual bool BFinalizeInit(CUtlVector<CUtlString>* pVecErrors);                                     // slot 2
    virtual void v03();
    virtual const char* GetTypeName() const;                                                             // slot 4 ("recipe component")
    virtual bool BWriteToAttribute(CAttribute_ItemDynamicRecipeComponent* pAttribute) const;             // slot 5

    // The match criteria (+0x08..+0x68), not used by the loot list component. The two lists are those the destructor
    // (server.dll:0x9c2d80) frees; guess: all names and the element type of m_vecCriteria18.
    uint64_t m_aCriteria08[2];
    CUtlVector<uint64_t> m_vecCriteria18;
    uint64_t m_aCriteria30[3];
    CUtlVector<OwnedMemPair16_t> m_vecCriteria48; // destructor server.dll:0x9cdd80
    uint64_t m_nCriteria60;
};
static_assert(sizeof(CEconTool_ItemDynamicRecipe::CBaseRecipeComponent) == 0x68, "CBaseRecipeComponent size");

// src: RTTI .?AVCDynamicRecipeComponentLootList@CEconTool_ItemDynamicRecipe@@ (vtable server.dll:0xf985e0)
class CEconTool_ItemDynamicRecipe::CDynamicRecipeComponentLootList : public CEconTool_ItemDynamicRecipe::CBaseRecipeComponent {
public:
    CDynamicRecipeComponentLootList();
    bool BInitFromKV(KeyValues* pKVComponent, CUtlVector<CUtlString>* pVecErrors, CEconTool_ItemDynamicRecipe* pTool) override; // server.dll:0x9c3c90 / client.dll:0x91c070
    bool BFinalizeInit(CUtlVector<CUtlString>* pVecErrors) override;                              // server.dll:0x9c3e80 / client.dll:0x91c260
    bool BWriteToAttribute(CAttribute_ItemDynamicRecipeComponent* pAttribute) const override; // server.dll:0x9c40c0 / client.dll:0x91c4a0

    CUtlSymbolLarge m_sLootList; // +0x68 guess: name; str "lootlist"
};
static_assert(offsetof(CEconTool_ItemDynamicRecipe::CDynamicRecipeComponentLootList, m_sLootList) == 0x68, "CDynamicRecipeComponentLootList::m_sLootList");
static_assert(sizeof(CEconTool_ItemDynamicRecipe::CDynamicRecipeComponentLootList) == 0x70, "CDynamicRecipeComponentLootList size");

// src: RTTI (nested names); sizes from the sized delete of server.dll:0x99d940 and 0x99d9f0. guess: the members, only their extent is known.
class CEconTool_ItemDynamicRecipe::CDynamicRecipeComponentSpecificItem : public CEconTool_ItemDynamicRecipe::CBaseRecipeComponent {
public:
    CDynamicRecipeComponentSpecificItem();
    bool BInitFromKV(KeyValues* pKVComponent, CUtlVector<CUtlString>* pVecErrors, CEconTool_ItemDynamicRecipe* pTool) override; // server.dll:0x9c3240 / client.dll:0x91b620

    CUtlSymbolLarge m_sItemName; // +0x68 guess: name; str "item"
    uint64_t m_nItemDetail;      // +0x70 guess: name; extent from sized delete 0x78 (server.dll:0x99d940)
};
static_assert(sizeof(CEconTool_ItemDynamicRecipe::CDynamicRecipeComponentSpecificItem) == 0x78, "CDynamicRecipeComponentSpecificItem size");

class CEconTool_ItemDynamicRecipe::CDynamicRecipeComponentSpecificItemFromLootList : public CEconTool_ItemDynamicRecipe::CBaseRecipeComponent {
public:
    CDynamicRecipeComponentSpecificItemFromLootList();
    bool BInitFromKV(KeyValues* pKVComponent, CUtlVector<CUtlString>* pVecErrors, CEconTool_ItemDynamicRecipe* pTool) override; // server.dll:0x9c39b0 / client.dll:0x91bd90

    CUtlSymbolLarge m_sItemName; // +0x68
    uint64_t m_nItemDetail;      // +0x70
    CUtlSymbolLarge m_sLootList; // +0x78 src: server.dll:0x9c3c59 ("lootlist")
};
static_assert(offsetof(CEconTool_ItemDynamicRecipe::CDynamicRecipeComponentSpecificItemFromLootList, m_sLootList) == 0x78, "CDynamicRecipeComponentSpecificItemFromLootList::m_sLootList");
static_assert(sizeof(CEconTool_ItemDynamicRecipe::CDynamicRecipeComponentSpecificItemFromLootList) == 0x80, "CDynamicRecipeComponentSpecificItemFromLootList size");

// guess: name; src: server.dll:0x9c47a0 / client.dll (str "components", "input", "output", "Failed to parse components
//        block in dynamic recipe"); arguments from the single call site in CEconTool_ItemDynamicRecipe::BInitFromKV
// guess: name; src: server.dll:0x9c4a20 (2146 B; str "chances", "type", "criteria_match", "specific_item", "item",
//        "lootlist"); arguments from the two call sites in 0x9c47a0 ("input" block with false, "output" with true)
bool BParseDynamicRecipeComponentBlock(KeyValues* pBlockKV,
                                       CUtlVector<CEconTool_ItemDynamicRecipe::CBaseRecipeComponent*>* pVecComponents,
                                       bool bIsOutput, CUtlVector<CUtlString>* pVecErrors,
                                       CEconTool_ItemDynamicRecipe* pTool);

bool BParseDynamicRecipeComponents(KeyValues* pUsageKV,
                                   CUtlVector<CEconTool_ItemDynamicRecipe::CBaseRecipeComponent*>* pVecComponents,
                                   CUtlVector<CUtlString>* pVecErrors, CEconTool_ItemDynamicRecipe* pTool);
