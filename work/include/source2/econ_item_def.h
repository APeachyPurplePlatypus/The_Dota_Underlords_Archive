#pragma once
// src: RTTI (.?AVCEconItemDefinition@@, .?AVIEconItemDefinition@@ in client.dll & server.dll)
//      str "visuals" @ 0xeb24c0
// Canonical Source 2 CEconItemDefinition header (reads tier0_memalloc.h read-only).

#include <stddef.h>
#include <stdint.h>

#include "econ_item.h"
#include "econ_style_index.h"
#include "tier0_memalloc.h"
#include "asset_modifier_container.h" // after tier0_memalloc.h: keyvalues.h would leave out its operator new
#include "tier1/utlvector.h"
#include "tier1/utlsymbollarge.h"

class CEconStyleInfo;
class CEconItemAttributeDefinition; // econ_item_attribute.h

struct EconVisualAsset_t {
    uint32_t m_nAssetId;
    EconVisualAsset_t() : m_nAssetId(0) {}
    explicit EconVisualAsset_t(uint32_t nId) : m_nAssetId(nId) {}
};
static_assert(sizeof(EconVisualAsset_t) == 0x04, "EconVisualAsset_t size");

// public TF2 econ_item_schema.h; the items a bundle contains (server.dll:0x9b7960)
struct bundleinfo_t {
    CUtlVector<class CEconItemDefinition*> vecItemDefs; // +0x00
};

typedef uint32_t econ_tag_handle_t; // as in econ_item_schema.h

// An item of a bundle by name, before the schema has every definition. guess: names; src: client.dll:0x90516c (element 0x10), 0x905240
struct BundleItemName_t {
    CUtlSymbolLarge m_sItemName; // +0x00
    int32_t m_nCount;            // +0x08; that many entries go into the bundle, client.dll:0x90536d
};
static_assert(sizeof(BundleItemName_t) == 0x10, "BundleItemName_t size");

// A line of the "treasure_chest" key. guess: names; src: client.dll:0x903706 (element 0x18), 0x903799..0x9037b2
struct TreasureChestLine_t {
    CUtlSymbolLarge m_sName; // +0x00 the name of the key itself
    CUtlSymbolLarge m_sText; // +0x08 "text"
    int32_t m_nDescColor;    // +0x10 "desc_color", index in the color table client.dll:0x10c9780
};
static_assert(sizeof(TreasureChestLine_t) == 0x18, "TreasureChestLine_t size");

struct CEconKeyValuesSymbol {
    int32_t m_nSym;
    explicit CEconKeyValuesSymbol(const char* pszName); // src: client.dll:0xbfc660
};
static_assert(sizeof(CEconKeyValuesSymbol) == 0x04, "CEconKeyValuesSymbol size");

struct CEconKeyValues {
    CEconKeyValues* FindKey(CEconKeyValuesSymbol sym); // src: client.dll:0xbfd270
};

class KeyValues;
class CUtlString;
class CEconItemSchema;

// src: server.dll:0x9bd12e..0x9bd767 ("player_card" KV block, sizeof 0xd8); guess: struct name
struct EconPlayerCardInfo_t {
    char m_szCardText[0x80];       // +0x00..+0x80
    CUtlSymbolLarge m_sName;       // +0x80 "name"
    CUtlSymbolLarge m_sPlayerImg;  // +0x88 "playerimage"
    int32_t m_nAge;                // +0x90 "age"
    CUtlSymbolLarge m_sCountry;    // +0x98 "country_code"
    CUtlSymbolLarge m_sRole;       // +0xa0 "role"
    CUtlSymbolLarge m_sTeamName;   // +0xa8 "team_name"
    CUtlSymbolLarge m_sTeamImage;  // +0xb0 "team_image"
    CUtlSymbolLarge m_sHeroes[3];  // +0xb8 "hero_%d"
    CUtlSymbolLarge m_sTagline;    // +0xd0 "tagline"
};
static_assert(sizeof(EconPlayerCardInfo_t) == 0xd8, "EconPlayerCardInfo_t size");

struct CEconItemVisuals {
    CAssetModifierContainer m_AssetModifiers; // +0x00..+0x28; searched by type number, client.dll:0x1ff400; guess: name
    CUtlVector<CUtlSymbolLarge>* m_pAnimationModifiers; // +0x28 "animation_modifiers" (server.dll:0x9bcea3..0x9bcfc4)
    int32_t m_iSkin;                  // +0x30 public TF2 name iSkin (server.dll:0x9c7e00 returns it without styles)
    uint16_t m_nField34;              // +0x34 (low byte = "skip_model_combine" server.dll:0x9bd062)
    bool m_bHideStylesFromUI;         // +0x36 public TF2 name bHideStylesFromUI; no style lines when set, client.dll:0x8e9a10
    bool m_bOnlyDisplayOnHeroModelChange; // +0x37 "only_display_on_hero_model_change" (server.dll:0x9bd08e; left uninitialized by ctor)
    CUtlMap<CUtlSymbolLarge, uint64_t, int, CDefLess<CUtlSymbolLarge> >* m_pCustomVisualsMap; // +0x38 sizeof 0x30, dtor server.dll:0x2817e0 / client.dll:0x123b40; guess: name
    CUtlVector<CEconStyleInfo*>* m_pStyles; // +0x40 public TF2 name m_Styles (server.dll:0x9c7e00: count, then an indexed CEconStyleInfo*)
    EconPlayerCardInfo_t* m_pPlayerCardInfo; // +0x48 "player_card" (server.dll:0x9bd0ee, sizeof 0xd8)

    CEconItemVisuals() {
        m_pCustomVisualsMap = nullptr;
        m_pPlayerCardInfo = nullptr;
        m_pStyles = nullptr;
        m_pAnimationModifiers = nullptr;
        m_iSkin = 0;
        m_nField34 = 0;
        m_bHideStylesFromUI = false;
    }

    // public TF2 perteamvisuals / GetNumStyles, GetStyleInfo forms (econ_item_view_styles.h)
    uint8_t GetNumStyles() const; // server.dll:0x9da120, client.dll:0x8db780
    const CEconStyleInfo* GetStyleInfo(style_index_t unStyle) const {
        if (m_pStyles && unStyle < m_pStyles->Count()) {
            return m_pStyles->Element(unStyle);
        }
        return nullptr;
    }

    void DestroySubA(); // src: client.dll:0x915290
    void BInitFromKV(CEconKeyValues* pKV, void* pSchema, void* pErrors); // src: client.dll:0x915470

    ~CEconItemVisuals() {
        DestroySubA();
    }
};
static_assert(sizeof(CEconItemVisuals) == 0x50, "CEconItemVisuals size");

class item_definition_index_t; // econ_item_tools.h

class IEconItemDefinition {
public:
    virtual item_definition_index_t GetDefinitionIndex() const; // slot 0: server.dll:0x20e6c0 (+0x18), returned through a pointer
    virtual const char* GetItemClass() const; // slot 1 ("dynamic_recipe", server.dll:0x99ab4a)
    virtual const char* GetItemBaseName() const; // slot 2: client.dll:0x92e30 (+0x48) public TF2 name
    virtual const char* GetItemTypeName() const;        // slot 3; guess: public TF2 IEconItemDefinition order
    virtual const char* GetItemDesc() const;            // slot 4; guess: public TF2 IEconItemDefinition order
    virtual const char* GetInventoryImage() const; // slot 5 (+0x28): public TF2 name; "image_inventory" (+0x78), server.dll:0x9a9730
    virtual const char* GetBasePlayerDisplayModel() const; // slot 6; guess: public TF2 IEconItemDefinition order
    virtual const char* GetPlayerDisplayModel(int iClass) const; // slot 7: server.dll:0x296ab0 (public TF2 name, guess: slot)
    virtual int GetEquipSlot() const;                   // slot 8 (+0x40): server.dll:0x95270 stub; guess: name (compared to m_nRequiredSlot in CEconTool_StrangePart::CanApplyTo)
    virtual const char* GetExtraWearableModel() const;  // slot 9; guess: public TF2 IEconItemDefinition order
    virtual uint8_t GetRarity() const;                           // slot 10: passed to GetRarityName, server.dll:0x99ac4e
    virtual int GetLoadoutSlot() const;                 // slot 11; guess: public TF2 IEconItemDefinition order
    virtual const char* GetIconURLSmall() const;        // slot 12; guess: name
    virtual const char* GetIconURLLarge() const;        // slot 13; guess: name
    virtual bool IsDefaultItem() const;                          // slot 14: guess: name; such an item cannot be deleted
};

class CEconItemDefinition : public IEconItemDefinition {
public:
    virtual bool IsBaseItemDef() const; // slot 15; guess: name
    virtual bool IsBundle() const; // slot 16 (+0x80): public TF2 name; server.dll:0x9b798a, 0x9b9a00
    virtual bool IsPackBundle() const; // slot 17; guess: public TF2 CEconItemDefinition order
    virtual bool IsPackItem() const;   // slot 18; guess: public TF2 CEconItemDefinition order
    virtual const char* GetAttachToModel() const; // slot 19; guess: name
    // The model that replaces pszModelName when the item is equipped, or null. guess: name; slot 20: server.dll:0x9ad6b0, client.dll:0x905db0
    virtual const char* GetReplacementEntityModel(const char* pszModelName) const;
    virtual bool HasVisuals() const; // slot 21; guess: name
    virtual void CopyFrom(const CEconItemDefinition& other); // slot 22; guess: name
    virtual ~CEconItemDefinition(); // slot 23: client.dll:0x8fdeb0, server.dll:0x9a5840
    virtual bool BInitFromKV(KeyValues* pKVItem, CEconItemSchema& schema, CUtlVector<CUtlString>* pVecErrors); // slot 24: server.dll:0x9a7f80
    virtual bool BInitFromTestItemKVs(int iNewDefIndex, KeyValues* pKVItem, CUtlVector<CUtlString>* pVecErrors); // slot 25: server.dll:0x9a5c50; guess: public TF2 name
    virtual void Precache(struct CEntityPrecacheContext* pContext) const; // slot 26: server.dll:0x9a7030 (242 B), client.dll:0x8ff6a0 guess: name; takes the context of an entity Precache (client.dll:0x93586e)
    virtual uint32_t GetNumSupportedHeroes() const; // slot 27 (+0xd8): server.dll:0x95270 stub; guess: name (CEconTool_StrangePart::CanApplyTo)
    virtual int GetSupportedHero(uint32_t unIndex) const; // slot 28 (+0xe0): server.dll:0x95270 stub; guess: name (CEconTool_StrangePart::CanApplyTo)
    virtual bool HasCustomParticles() const; // slot 29: server.dll:0x951f0 stub; guess: name
    virtual const char* GetParticleFolder() const; // slot 30 (+0xf0): server.dll:0x2969f0, returns +0xf8 (KV "particle_folder"); guess: name
    // Merges the prefab of the item into its keys, then calls BInitFromKV. guess: name; server.dll:0x9a7e10
    bool BInitFromKVWithPrefab(const KeyValues* pKVItem, CEconItemSchema& schema, CUtlVector<CUtlString>* pVecErrors);

    // public TF2 name; server.dll:0x9ac5c0
    bool BInitItemMappings(CEconItemSchema& schema, CUtlVector<CUtlString>* pVecErrors);
    // guess: name; str "Unable to find item definition '%s' for bundle '%s'."; server.dll:0x9acba0, client.dll:0x9052a0
    bool BInitBundle(CEconItemSchema& schema, CUtlVector<CUtlString>* pVecErrors);
    // guess: name; str "branding", "corporation_id", "team_id"; server.dll:0x9a6de0
    void BInitBranding(KeyValues* pKVItem, CEconItemSchema& schema, CUtlVector<CUtlString>* pVecErrors);

    KeyValues* m_pKVItem;                        // +0x08 public TF2 name; the merged keys, unless econ_memory_optimization is set
    uint8_t m_OpaqueHead[0x08];                  // +0x10..+0x18 // RULE-EXCEPTION: filler-member, opaque CEconItemDefinition prefix before m_nDefIndex
    uint32_t m_nDefIndex;                        // +0x18 public TF2 name; returned by GetDefinitionIndex, read at client.dll:0x1cf04d
    uint8_t m_OpaqueHead1c[0x04];                // +0x1c..+0x20 // RULE-EXCEPTION: filler-member, opaque CEconItemDefinition fields before m_unMinItemLevel
    uint8_t m_unMinItemLevel;                    // +0x20 public TF2 name; "min_ilevel", client.dll:0x9007f2
    uint8_t m_unMaxItemLevel;                    // +0x21 public TF2 name; "max_ilevel", client.dll:0x900858
    uint8_t m_nItemRarity;                       // +0x22 public TF2 name; returned by GetRarity, client.dll:0x666260
    bool m_bEnabled;                             // +0x23 guess: public TF2 name; tested for the whitelist command, server.dll:0x9c0f30
    uint8_t m_nReserved24;                       // +0x24
    uint8_t m_nDefaultDropQuantity;              // +0x25 public TF2 name; "default_drop_quantity", client.dll:0x9008ba
    uint8_t m_nReserved26[2];                    // +0x26
    uint32_t m_nCapabilities;                    // +0x28
    CUtlVector<CEconItemAttrEntry> m_vecStaticAttributes; // +0x30 public SDK (element static_attrib_t there): server.dll:0x9d03d0
    CUtlSymbolLarge m_pszItemBaseName;           // +0x48 public TF2 name; the item name of the schema messages
    uint8_t m_OpaqueGap50[0x18];                 // +0x50..+0x68 // RULE-EXCEPTION: filler-member, opaque CEconItemDefinition fields before m_rtExpiration (+0x68)
    uint32_t m_rtExpiration;                     // +0x68 public TF2 name: server.dll:0x99a7c4
    uint8_t m_OpaqueGap6c[0x0c];                 // +0x6c..+0x78 // RULE-EXCEPTION: filler-member, opaque CEconItemDefinition fields before m_sInventoryImage (+0x78)
    CUtlSymbolLarge m_sInventoryImage;           // +0x78 public TF2 name; "image_inventory", server.dll:0x9a9730
    uint8_t m_OpaqueGap80[0x08];                 // +0x80..+0x88 // RULE-EXCEPTION: filler-member, opaque CEconItemDefinition field before m_sInventoryImageOverlay (+0x88)
    CUtlSymbolLarge m_sInventoryImageOverlay;    // +0x88 public TF2 name; "image_inventory_overlay", server.dll:0x9a97da
    CUtlVector<CUtlSymbolLarge> m_vecPlayerModels; // +0x90 guess: name; "model_player", "model_player%i", client.dll:0x902135
    int32_t m_iInventoryImagePosition[2];        // +0xa8 public TF2 name; "image_inventory_pos_x", "image_inventory_pos_y", client.dll:0x901ecf
    int32_t m_iInventoryImageSize[2];            // +0xb0 public TF2 name; "image_inventory_size_w", "image_inventory_size_h", client.dll:0x901f97
    const class CEconItemSetDefinition* m_pItemSetDef; // +0xb8 public TF2 name; cleared with its set, client.dll:0x912f69
    CEconItemVisuals* m_pVisuals;                // +0xc0
    uint8_t m_OpaqueGapC8[0x08];                 // +0xc8..+0xd0 // RULE-EXCEPTION: filler-member, opaque CEconItemDefinition field before m_pTool (+0xd0)
    class IEconTool* m_pTool;                    // +0xd0 public TF2 name m_pTool (server.dll:0x9bca1b)
    bundleinfo_t* m_pBundleInfo;                 // +0xd8 public TF2 name m_BundleInfo
    CUtlVector<BundleItemName_t>* m_pvecBundleItemNames; // +0xe0 guess: name; read with the bundle, looked up by name at client.dll:0x90535c
    uint8_t m_OpaqueGapE8[0x08];                 // +0xe8..+0xf0 // RULE-EXCEPTION: filler-member, opaque CEconItemDefinition field before m_nBrandID (+0xf0)
    int32_t m_nBrandID;                          // +0xf0 guess: name; "corporation_id" or "team_id" of the "branding" key
    int32_t m_nBrandType;                        // +0xf4 guess: name; -1 none, 0 team, 1 corporation
    uint8_t m_OpaqueGapF8[0x18];                 // +0xf8..+0x110 // RULE-EXCEPTION: filler-member, opaque CEconItemDefinition fields before m_pszDefinitionName (+0x110)
    const char* m_pszDefinitionName;             // +0x110 src: public TF2 econ_item_schema.h name (loot list key names, server.dll:0x9a311c / client.dll:0x8fb78c)
    uint64_t m_nReserved118;                     // +0x118
    uint8_t m_nFlags;                            // +0x120
    bool m_bRemovePriceBlockFromStore : 1;       // +0x121 bit 0 "remove_price_block_from_store", client.dll:0x902ae1 guess: name from the key
    bool m_bHideTradeCraftDelete : 1;            // bit 1 "hide_tradecraftdelete", client.dll:0x902cd2 guess: name from the key
    bool m_bIgnoreInCollectionView : 1;          // bit 2 "ignore_in_collection_view", client.dll:0x90147f
    bool m_bAlwaysSendToServers : 1;             // bit 3 "always_send_to_servers", client.dll:0x902e62 guess: name from the key
    bool m_bPreventGifting : 1;                  // bit 4 "prevent_gifting", client.dll:0x902ed4 guess: name from the key
    bool m_bHideQuantity : 1;                    // bit 5 "hide_quantity", client.dll:0x902f46 guess: name from the key
    bool m_bShowItemAssetLootList : 1;           // bit 6 "show_item_asset_loot_list", client.dll:0x902d46 guess: name from the key
    bool m_bAllowedInMatch : 1;                  // bit 7 public TF2 name m_bAllowedInThisMatch; server.dll:0x9c0d82
    bool m_bUnnamedFlag122_0 : 1;                // +0x122 bit 0 // RULE-EXCEPTION: filler-member, cleared at client.dll:0x90140f, role unresolved
    bool m_bOverrideAttackAttachments : 1;       // bit 1 "override_attack_attachments", client.dll:0x9029fd
    bool m_bProperName : 1;                      // bit 2 public TF2 name; "propername", client.dll:0x902632
    bool m_bHasBeenLoaded : 1;                   // bit 3 public TF2 name; set by CInventoryManager::GameInit, client.dll:0x8f2922 / server.dll:0x99af3a
    bool m_bHideBodyGroupsDeployedOnly : 1;      // bit 4 public TF2 name; "hide_bodygroups_deployed_only", client.dll:0x9024df
    bool m_bAttachToHands : 1;                   // bit 5 public TF2 name; "attach_to_hands", client.dll:0x902550
    bool m_bAttachToHandsVMOnly : 1;             // bit 6 public TF2 name; "attach_to_hands_vm_only", client.dll:0x9025c1
    bool m_bFlipViewModel : 1;                   // bit 7 public TF2 name; "flip_viewmodel", client.dll:0x9026a3
    uint8_t m_OpaqueGap123[0x0d];                // +0x123..+0x130 // RULE-EXCEPTION: filler-member, opaque CEconItemDefinition fields before m_pszArmoryRemap (+0x130)
    CUtlSymbolLarge m_pszArmoryRemap;            // +0x130 public TF2 name
    CUtlSymbolLarge m_pszStoreRemap;             // +0x138 public TF2 name
    uint32_t m_unArmoryRemap;                    // +0x140 public TF2 name m_unArmoryRemap
    uint32_t m_unStoreRemap;                     // +0x144 public TF2 name m_unStoreRemap
    uint8_t m_OpaqueGap148[0x20];                // +0x148..+0x168 // RULE-EXCEPTION: filler-member, opaque CEconItemDefinition fields before m_iDefaultLoadoutSlot (+0x168)
    int32_t m_iDefaultLoadoutSlot;               // +0x168 src: client.dll:0x936261; public TF2 name, guess: meaning
    uint8_t m_OpaqueGap16c[0x0c];                // +0x16c..+0x178 // RULE-EXCEPTION: filler-member, opaque CEconItemDefinition fields before m_pvecTreasureChestLines (+0x178)
    CUtlVector<TreasureChestLine_t>* m_pvecTreasureChestLines; // +0x178 guess: name; "treasure_chest", client.dll:0x9035b9
    uint32_t m_unSetItemRemap;                   // +0x180 public TF2 name; "set_item_remap", client.dll:0x90398e
    uint32_t m_unPriceID;                        // +0x184 src: client.dll:0xe635e, first half of the key of the schema's price map; guess: name
    CUtlVector<econ_tag_handle_t> m_vecTags;     // +0x188 public TF2 name; "tags", client.dll:0x904589

    uint32_t GetExpirationDate() const { return m_rtExpiration; } // public TF2 name
    bool IsHidden() const { return (m_nFlags & 0x02) != 0; }   // guess: name; server.dll:0x9c0f36
    bool IsBaseItem() const { return (m_nFlags & 0x08) != 0; } // guess: name; server.dll:0x9c0f36
    void SetAllowedInMatch(bool bAllowed) { m_bAllowedInMatch = bAllowed; } // public TF2 name
    const bundleinfo_t* GetBundleInfo() const { return m_pBundleInfo; } // public TF2 name
    void SetHasBeenLoaded(bool bLoaded) { m_bHasBeenLoaded = bLoaded; } // public TF2 name
    const char* GetDefinitionName() const { return m_pszDefinitionName; } // public TF2 name

    // public SDK econ_item_schema.h; bodies in econ_item_def_attributes.h
    void IterateAttributes(IEconItemAttributeIterator* pIterator) const;
    bool FindAttribute(const CEconItemAttributeDefinition* pAttrDef) const; // server.dll:0x9d03d0 / client.dll:0x927620
    EconVisualAsset_t GetVisualAsset(int32_t nIndex) const;
    void BInitVisuals(CEconKeyValues* pRootKV, void* pSchema, void* pErrors);
};
static_assert(offsetof(CEconItemDefinition, m_nCapabilities) == 0x28, "CEconItemDefinition::m_nCapabilities");
static_assert(offsetof(CEconItemDefinition, m_pVisuals) == 0xc0, "CEconItemDefinition::m_pVisuals");
static_assert(offsetof(CEconItemDefinition, m_pBundleInfo) == 0xd8, "CEconItemDefinition::m_pBundleInfo");
static_assert(offsetof(CEconItemDefinition, m_pszDefinitionName) == 0x110, "CEconItemDefinition::m_pszDefinitionName");
static_assert(offsetof(CEconItemDefinition, m_nFlags) == 0x120, "CEconItemDefinition::m_nFlags");
static_assert(sizeof(CEconItemDefinition) == 0x1a0, "CEconItemDefinition size"); // deleting destructor client.dll:0x8fde89
static_assert(offsetof(CEconItemDefinition, m_iDefaultLoadoutSlot) == 0x168, "CEconItemDefinition::m_iDefaultLoadoutSlot");
static_assert(offsetof(CEconItemDefinition, m_unPriceID) == 0x184, "CEconItemDefinition::m_unPriceID");
static_assert(offsetof(CEconItemDefinition, m_pszArmoryRemap) == 0x130, "CEconItemDefinition::m_pszArmoryRemap");

// guess: name. The first modifier of one class that an item definition has, or null.
template <class MODIFIER>
const MODIFIER* GetFirstAssetModifier(const CEconItemDefinition* pItemDef) {
    if (!pItemDef || !pItemDef->m_pVisuals)
        return nullptr;
    const CAssetModifierContainer::ModifierList_t* pModifiers = pItemDef->m_pVisuals->m_AssetModifiers.GetModifiers<MODIFIER>();
    if (!pModifiers || pModifiers->Count() <= 0)
        return nullptr;
    return static_cast<const MODIFIER*>(pModifiers->Element(0));
}

// guess: name. The modifier of one class that an item definition has for an asset, or null.
template <class MODIFIER>
const MODIFIER* FindAssetModifier(const CEconItemDefinition* pItemDef, const char* pszAssetName) {
    if (!pItemDef || !pszAssetName || !pItemDef->m_pVisuals)
        return nullptr;
    return pItemDef->m_pVisuals->m_AssetModifiers.FindModifier<MODIFIER>(pszAssetName);
}
