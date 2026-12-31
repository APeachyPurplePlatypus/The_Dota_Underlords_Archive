#pragma once
// src: RTTI .?AVCEconItemSchema@@ (base .?AVIEconItemSchema@@; derived .?AVCDACItemSchema@@); vtables server.dll
//      0xda8b80 / client.dll 0xe42940 (77 slots); constructor server.dll:0x9ad820 / client.dll:0x905f20 (stores every
//      member up to 0x690); public SDK 2013 game/shared/econ/econ_item_schema.h (same class family: member and method
//      names are the SDK's wherever the role is the same; everything else is marked `guess:`).
// Typed by cl2 (2026-11-30) in place of the filler stand-in, which lives on as legacy/econ_item_schema.h for the
// sources listed in work/notes/legacy-header-users.md.
//
// Server storage extends through +0x690. Map value classes that have not been
// decoded are forward declared. The following table records layout evidence:
//   +0x108 CUtlMap<int, 0x40-byte element, int, CDefLess>: node 0x58, the element owns a CUtlVector at +0x18
//          (helper 0x297870); filled by the "items_autographs" parser server.dll:0x9b5e50
//   +0x138 CUtlHashMapLarge<int, pointer> (helper 0x1dd410, the one m_mapItems uses); server.dll:0x9b9800 inserts
//          with the key read from an item definition (+0x110)
//   +0x190 CEconItemDefinition* m_pDefaultItemDefinition (str "No default item definition set up for item schema")
//   +0x198 CUtlMap<int, 0x60-byte element>: node 0x78 (helper 0x2979b0); GetAttributeDefinition (slot 23) = m_mapAttributes
//   +0x1c8 CUtlMap, node 0x48 (helper 0x297a70, elements own memory)
//   +0x1f8 CUtlMap, node 0x40 (helper 0x297bc0)      +0x228 CUtlMap, node 0x40 (same helper)
//   +0x258 CUtlMap, node 0x20: symbol -> CEconItemSetDefinition* (slots 43, 44, 46)
//   +0x288 CUtlMap (helper 0x1f41b0, stride not read)
//   +0x2b8 string-keyed map with a function-pointer less (server.dll:0x209ba0), node 0xe0, element =
//          CEconLootListDefinition BY VALUE (destructor 0x99fdb0 called per node by 0x297c80): slots 27..31. Its Find
//          (slots 28 / 30) compares keys only and builds no dummy node, on Windows and on macOS (mac552 server
//          0x541ad0): not the public CUtlMap::Find text; no shared CUtlDict of that form exists yet.
//   +0x2e8 CUtlVector            +0x300 string-keyed map (same less), node 0x20 (helper 0x1f2750)
//   +0x330 CUtlMap, node 0x20 (helper 0x2817e0, elements own memory)
//   +0x360 CUtlMap, node 0x38 (helper 0x297790, shared with m_mapQualities)
//   +0x390 CUtlVector            +0x3a8 / +0x3d8 CUtlMap, node 0x20 (helper 0x1f9ec0)
//   +0x408 eight bytes the constructor does not write
//   +0x410 CUtlMap, node 0x20 (slots 60 / 61 read it)
//   +0x440 CUtlVector<CEconColorDefinition*> (walked by the colour handle, server.dll:0x9d0c67)
//   +0x458 CUtlMap<int, 0x28-byte element>: node 0x40; the "sound_materials" parser server.dll:0x9b2e70, slots 49..51
//   +0x488 string-keyed map, node 0x20: the tag table of GetHandleForTag (server.dll:0x9b96c0)
//   +0x4b8 CUtlMap, node 0x40 (helper 0x298010)      +0x4e8 CUtlMap, node 0x18 (helper 0x2980f0)
//   +0x518 / +0x548 / +0x578 / +0x5a8 / +0x5d8 five string-keyed maps, node 0x20 (helper 0x297ee0)
//   +0x608 pointer, +0x610 CUtlVector, +0x628 bool
//   +0x630 CUtlMap<unsigned 4-byte key, ...>, node 0x20 (slot 42 server.dll:0x9ba180)
//   +0x660 dictionary of the test item sets, node 0x20   +0x690 server end
// Vtable (77 slots, server.dll addresses) for the slots not named below: 32 0x9a7d50, 33 0x9b7a10, 34 0x9b7ca0,
// 35 0x9b4a00, 36 0x9b5590 (item sets), 37 0x9bc870, 38 0x9bc800, 39 0x9b9800, 40 0x9b9b30, 41 0x9b9eb0, 42 0x9ba180,
// 43 0x9ba1c0, 44 0x9ba670, 45 0x9ba9d0, 46 0x9bac20, 47 0x9bafc0, 48 0x9bb1d0, 49 0x9bc0a0, 50 0x9bc140, 51 0x297230,
// 52 0x9bc200, 53 0x9bb3a0, 54 0x9bb400, 55 0x9bb410, 56 0x9bc420, 58 0x297240, 59 0xb2c80, 60 0x297280, 61 0x297290,
// 63 0x2972c0, 64 0x2972f0, 65 0x297310, 66 0xa1560, 67 0x9adfb0 (tool factory), 68..71 0x95180, 73 0x9b7960,
// 74 0x9b4780, 75 0x9b1460 (attribute types).

#include <stddef.h>
#include <stdint.h>

#include "tier1_containers.h" // CUtlSymbolLarge, CUtlVector
#include "tier1/utlhashmaplarge.h"
#include "tier1/utldict.h"
#include "tier1/utlmap.h"
#include "econ_item_definition_index.h"

class KeyValues;
class CUtlString;
class CUtlBuffer;
class CEconItemDefinition;
class CEconItemSetDefinition;  // econ_item_set_definition.h
class CEconItemAttributeDefinition;
class CEconLootListDefinition;
class CEconColorDefinition;
class ISchemaAttributeType;
class CEconSoundMaterialDefinition;
class CItemLevelingDefinition;
struct attachedparticlesystem_t;
struct autograph_t;             // econ_schema_map_elements.h
struct AssetModifier_t;         // econ_schema_map_elements.h
struct ItemPartner_t;           // econ_schema_map_elements.h
struct kill_eater_score_type_t; // econ_schema_map_elements.h

// src: public TF2 econ_item_constants.h econ_tag_handle_t (uint16 there; 4 bytes in this build: CUtlVector element
//      shift 2 in CEconTool_StrangePart::BInitFromKV)
typedef uint32_t econ_tag_handle_t;

// src: public SDK 2013 econ_item_constants.h attrib_colors_t (the value indexes the 20-entry colour-name table at
//      server.dll 0x11fab10, stride 0x18: CEconItemRarityDefinition::BInitFromKV 0x99e251, GetRarityColor 0x9bbedb)
typedef int attrib_colors_t;

// src: public SDK 2013 econ_item_schema.h CEconItemQualityDefinition. Layout from BInitFromKV server.dll:0x99db50
//      ("value" -> +0x00, "sortPriority" -> word +0x04, "canSupportSet" -> +0x06, "exportAssetTag" -> +0x07, the
//      section name -> +0x08, "displayName" -> +0x10, "hexColor" -> +0x18; every string is interned in the schema
//      symbol table at server.dll 0x12bdab8) and from the map node stride 0x38.
class CEconItemQualityDefinition {
public:
    // src: server.dll:0x9ca49e..0x9ca4b6 (+0x00=INT32_MAX, +0x04=0, +0x06=false, +0x07=true, symbols null)
    CEconItemQualityDefinition()
        : m_nValue(INT32_MAX), m_unSortPriority(0), m_bCanSupportSet(false), m_bExportAssetTag(true) {}

    // src: server.dll:0x99db50; the second parameter is never read (mac552 server 0xacdcb0 receives four arguments
    //      and ignores the third; later public econ code passes the schema here). guess: its type and name.
    bool BInitFromKV(KeyValues* pKVQuality, class CEconItemSchema& pschema, CUtlVector<CUtlString>* pVecErrors = nullptr);

    int32_t GetDBValue() const { return m_nValue; }
    // src: public SDK 2013 (`!m_strName.IsEmpty() ? m_strName.String() : "unknown"`); the name is a symbol here
    const char* GetName() const { return m_sName.m_pString ? m_sName.m_pString : "unknown"; }
    bool CanSupportSet() const { return m_bCanSupportSet; }

private:
    int32_t m_nValue;                // +0x00
    uint16_t m_unSortPriority;       // +0x04 guess: name ("sortPriority")
    bool m_bCanSupportSet;           // +0x06
    bool m_bExportAssetTag;          // +0x07 guess: name ("exportAssetTag")
    CUtlSymbolLarge m_sName;         // +0x08
    CUtlSymbolLarge m_sDisplayName;  // +0x10 guess: name ("displayName")
    CUtlSymbolLarge m_sHexColor;     // +0x18 ("hexColor")
};
static_assert(sizeof(CEconItemQualityDefinition) == 0x20, "CEconItemQualityDefinition size");

// src: public SDK 2013 econ_item_schema.h CEconItemRarityDefinition. Layout from BInitFromKV server.dll:0x99e040
//      ("value" -> +0x00, "color" -> +0x04 through the colour-name table, the section name -> +0x08, "loc_key" ->
//      +0x10, "loot_list" -> +0x18, "recycle_list" -> +0x20, "next_rarity" -> +0x28, "weight" -> float +0x38), the
//      default element built by the map insert server.dll:0x9ca5e8 (value 0x7fffffff, the five symbols null; +0x04,
//      +0x30 and +0x38 are left alone) and the map node stride 0x58.
class CEconItemRarityDefinition {
public:
    CEconItemRarityDefinition() : m_nValue(INT32_MAX) {}

    bool BInitFromKV(KeyValues* pKVRarity, KeyValues* pKVRarityWeights, class CEconItemSchema& pschema, CUtlVector<CUtlString>* pVecErrors = nullptr); // src: server.dll:0x99e040

    int32_t GetDBValue() const { return m_nValue; }
    const char* GetName() const { return m_sName.m_pString ? m_sName.m_pString : "unknown"; }
    const char* GetLocKey() const { return m_sLocKey.String(); }
    const char* GetLootList() const { return m_sLootList.String(); }
    attrib_colors_t GetAttribColor() const { return m_iAttribColor; }

private:
    int32_t m_nValue;                    // +0x00
    attrib_colors_t m_iAttribColor;      // +0x04
    CUtlSymbolLarge m_sName;             // +0x08
    CUtlSymbolLarge m_sLocKey;           // +0x10
    CUtlSymbolLarge m_sLootList;         // +0x18
    CUtlSymbolLarge m_sRecycleLootList;  // +0x20
    CUtlSymbolLarge m_sNextRarity;       // +0x28
    // src: public SDK 2013 has `int m_iWhiteCount; int m_iBlackCount;` between the strings and m_flWeight; here the
    //      eight bytes at +0x30 are written by neither the constructor nor BInitFromKV (no reader found either).
    int32_t m_iWhiteCount;               // +0x30 guess: SDK name by position
    int32_t m_iBlackCount;               // +0x34 guess: SDK name by position
    float m_flWeight;                    // +0x38
};
static_assert(sizeof(CEconItemRarityDefinition) == 0x40, "CEconItemRarityDefinition size");

// src: public SDK 2013 econ_item_schema.h CEconColorDefinition. Layout from BInitFromKV server.dll:0x99e780 (the
//      section name -> +0x00, "color_name" -> +0x08, "hex_color" -> +0x10, all interned symbols; parsed RGB ints ->
//      +0x18, +0x1c, +0x20, read by CItemSocket_Color::GetLocalizedDesc server.dll:0x9bf180 / client.dll:0x917730).
class CEconColorDefinition {
public:
    bool BInitFromKV(KeyValues* pKVColor, CUtlVector<CUtlString>* pVecErrors = nullptr); // src: server.dll:0x99e780

    const char* GetName() const { return m_sName.String(); }
    const char* GetColorName() const { return m_sColorName.String(); }
    const char* GetHexColor() const { return m_sHexColor.String(); }
    int GetRed() const { return m_nRed; }
    int GetGreen() const { return m_nGreen; }
    int GetBlue() const { return m_nBlue; }

private:
    CUtlSymbolLarge m_sName;      // +0x00
    CUtlSymbolLarge m_sColorName; // +0x08
    CUtlSymbolLarge m_sHexColor;  // +0x10
    int m_nRed;                   // +0x18
    int m_nGreen;                 // +0x1c
    int m_nBlue;                  // +0x20
};
static_assert(sizeof(CEconColorDefinition) == 0x28, "CEconColorDefinition size");

// src: public SDK 2013 econ_item_schema.h CSchemaFieldHandle<T> (a schema lookup by name, refreshed when the schema's
//      reset count changes). 0x18 bytes: the colour table below has that stride. The conversion is out of line for
//      CEconColorDefinition (server.dll:0x9d0c10: null name -> NULL, generation compare against the item system's
//      schema, GetColorDefinitionByName expanded in it); its body is not reconstructed (it walks the colour vector at
//      schema +0x440, beyond the typed part of CEconItemSchema).
template <class T>
class CSchemaFieldHandle {
public:
    explicit CSchemaFieldHandle(const char* szName);
    ~CSchemaFieldHandle();

    operator const T*() const; // bodies: econ_item_def_attributes.h
    const T* operator->() const { return static_cast<const T*>(*this); }
    const char* GetName() const { return m_szName; }

private:
    const T* GetTypedRef() const;

    const char* m_szName;                  // +0x00
    mutable const T* m_pRef;               // +0x08
    mutable uint32_t m_unSchemaGeneration; // +0x10
    bool m_bOwnsName;                      // +0x14 guess: name; the destructor frees the name when set (server.dll:0xc45df0)
};
template <>
CSchemaFieldHandle<CEconColorDefinition>::operator const CEconColorDefinition*() const;
typedef CSchemaFieldHandle<CEconItemAttributeDefinition> CSchemaAttributeDefHandle;
typedef CSchemaFieldHandle<CEconColorDefinition> CSchemaColorDefHandle;
static_assert(sizeof(CSchemaColorDefHandle) == 0x18, "CSchemaColorDefHandle size");

// src: public SDK 2013 econ_item_constants.cpp g_AttribColorDefs (file-static there; here the rarity and item
//      definition parsers and GetRarityColor all use the table at server.dll:0x11fab10, 20 entries, dynamic
//      initialiser server.dll:0x88e40)
extern CSchemaColorDefHandle g_AttribColorDefs[];

// src: public SDK 2013 econ_item_constants.cpp GetHexColorForAttribColor (same expression and the same "#ebe2ca"
//      default). guess: inline here - the module has no out-of-line copy (the string has one user, GetRarityColor
//      server.dll:0x9bbf2b, which evaluates the handle twice as this expression does).
inline const char* GetHexColorForAttribColor(attrib_colors_t unAttribColor)
{
    return g_AttribColorDefs[unAttribColor] ? g_AttribColorDefs[unAttribColor]->GetHexColor() : "#ebe2ca";
}

// src: RTTI .?AVIEconItemSchema@@ (the only base). The interface body is not reconstructed: no code in the three
//      modules shows where its declarations stop, so the virtual list is written out in CEconItemSchema.
class IEconItemSchema {};

// src: assert text of the item set map (client.dll:0x92a1a0); ordered by the address of the interned text (signed compare,
//      client.dll:0x912a97)
class CEconSchemaSymbol {
public:
    CEconSchemaSymbol() : m_pString(nullptr) {}
    CEconSchemaSymbol(const CUtlSymbolLarge& sSymbol) : m_pString(sSymbol.m_pString) {}
    bool operator<(const CEconSchemaSymbol& other) const {
        return reinterpret_cast<intptr_t>(m_pString) < reinterpret_cast<intptr_t>(other.m_pString);
    }
    const char* m_pString;
};

class CEconItemSchema : public IEconItemSchema {
public:
    // The virtual list in vtable order. Names: public SDK 2013 where the body is the SDK's, `guess:` otherwise,
    // numbered placeholders for the slots whose bodies have not been read yet (addresses in the table at the top).
    virtual bool BInit(const char* fileName, const char* pathID, CUtlVector<CUtlString>* pVecErrors = nullptr); // slot 0: server.dll:0x9af8c0
    virtual bool BInitLootLists(KeyValues* pKVLootLists, CUtlVector<CUtlString>* pVecErrors = nullptr, bool bAllowUnknown = false); // slot 1: server.dll:0x9b5a10, client.dll:0x90e230 ("Duplicate lootlist name (%s) found!")
    virtual int GetItemDefinitionCount() const { return m_mapItems.Count(); } // slot 2: guess: name; server.dll:0x296eb0
    virtual CEconItemDefinition* GetItemDefinitionByMapIndex(int iMapIndex); // slot 3: guess: name; server.dll:0x296ec0
    virtual CEconItemDefinition* GetItemDefinition(int iItemIndex); // slot 4: server.dll:0x296ef0
    virtual CEconItemDefinition* GetDefaultItemDefinition(); // slot 5: server.dll:0x296f70
    // Slots 6..13 and 62 point to the same zero-return body (server 0x95270) in both schema vtables.
    virtual void v06();
    virtual const char* GetSlotName(int nSlotIndex) const;         // slot 7: guess: name (CDACItemSchema)
    virtual void* LookupSlotByName(const char* pszSlotName) const; // slot 8: guess: name (CDACItemSchema)
    virtual void v09(); virtual void v10(); virtual void v11(); virtual void v12();
    virtual void v13();
    virtual int GetQualityDefinitionCount() const { return m_mapQualities.Count(); } // slot 14: guess: name; server.dll:0x296f80
    virtual const char* GetQualityName(uint8_t iQuality);   // slot 15: guess: name; server.dll:0x9bbbd0
    virtual int GetQualityIndex(const char* pszQuality);    // slot 16: guess: name; server.dll:0x9bbc60
    virtual int GetRarityDefinitionCount() const { return m_mapRarities.Count(); } // slot 17: server.dll:0x296f90
    virtual const char* GetRarityName(uint8_t iRarity);     // slot 18: server.dll:0x9bbd20
    virtual const char* GetRarityLocKey(uint8_t iRarity);   // slot 19: server.dll:0x9bbdb0
    virtual const char* GetRarityColor(uint8_t iRarity);    // slot 20: server.dll:0x9bbe40
    virtual const char* GetRarityLootList(uint8_t iRarity); // slot 21: guess: name; server.dll:0x9bbf50
    virtual int GetRarityIndex(const char* pszRarity);      // slot 22: server.dll:0x9bbfe0
    // final: all 23 lookups after ItemSystem() in server.dll are inlined (0x99621c, 0x9c883b, ...), none goes through the vtable
    virtual CEconItemAttributeDefinition* GetAttributeDefinition(int iAttribIndex) final; // slot 23: server.dll:0x296fa0
    virtual int GetAttributeDefinitionCount() const;        // slot 24: guess: name; server.dll:0x297020
    virtual CEconItemAttributeDefinition* GetAttributeDefinitionByMapIndex(int iMapIndex); // slot 25: guess: name; server.dll:0x9b54c0
    virtual CEconItemAttributeDefinition* GetAttributeDefinitionByName(const char* pszDefName); // slot 26: server.dll:0x9b5500
    virtual void RemoveAllLootLists();                      // slot 27: guess: name; server.dll:0x297030
    virtual const CEconLootListDefinition* GetLootListByName(const char* pListName, int* out_piIndex = nullptr) const; // slot 28: server.dll:0x297040
    virtual const CEconLootListDefinition* GetLootListByIndex(int iIdx) const; // slot 29: server.dll:0x297130
    virtual int GetLootListIndex(const char* pListName) const; // slot 30: guess: name; server.dll:0x297170
    virtual int GetLootListCount() const;                   // slot 31: guess: name; server.dll:0x297220
   
    virtual KeyValues* FindDefinitionPrefabByName(const char* pszPrefabName) const; // slot 32: public TF2 name (server.dll:0x9a7ec1)
    virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36();
    // slot 37: the non-const overload of the next one (public TF2), which it jumps to: client.dll:0x914f50,
    // server.dll:0x9bc870. guess: name, kept apart from slot 38 so that calls through a non-const schema do not change.
    virtual CEconItemDefinition* GetMutableItemDefinitionByName(const char* pszDefName);
    virtual CEconItemDefinition* GetItemDefinitionByName(const char* pszDefName) const; // slot 38: public TF2 name; server.dll:0x9bc800
    virtual void ItemTest_CreateTestItem(item_definition_index_t unDefIndex, KeyValues* pKVItem); // slot 39: client.dll:0x912020 guess: name, after the ItemTest_ messages
    virtual void ItemTest_DeleteTestItem(item_definition_index_t unDefIndex); // slot 40: client.dll:0x912310 guess: name
    virtual void ItemTest_DeleteAllTestItems(); /* slot 41: client.dll:0x912660 guess: name */ virtual bool IsLoanerItemDefinition(uint32_t unDefIndex) const; /* slot 42: server.dll:0x9ba180 guess: name */
    virtual CEconItemSetDefinition* ItemTest_CreateTestItemSet(KeyValues* pKVItemSet); // slot 43: client.dll:0x912970 (name in its messages)
    virtual void ItemTest_DeleteTestItemSet(const char* pszSetName); // slot 44: client.dll:0x912e20 guess: name
    virtual void GetTestItemSetNames(CUtlVector<CUtlString>& vecNames) const; // slot 45: client.dll:0x913180 guess: name
    virtual void ItemTest_DeleteAllTestItemSets(); // slot 46: client.dll:0x9133d0 guess: name
    virtual void GetTestItemDefinitionIndices(CUtlVector<item_definition_index_t>& vecIndices) const; // slot 47: client.dll:0x913770 guess: name
    virtual void GetItemDefinitionIndices(CUtlVector<item_definition_index_t>& vecIndices) const; // slot 48: server.dll:0x9bb1d0 guess: name
    // slots 49 to 52 read m_mapSoundMaterials. guess: names
    virtual const char* GetSoundMaterialNameByID(int nID) const;      // slot 49: server.dll:0x9bc0a0, "unknown" without a name
    virtual int GetSoundMaterialIDByName(const char* pszName) const;  // slot 50: server.dll:0x9bc140, client.dll:0x914820
    virtual int GetSoundMaterialCount() const;                        // slot 51: server.dll:0x297230
    virtual int GetSoundMaterialIDByIndex(int nIndex) const;          // slot 52: server.dll:0x9bc200, client.dll:0x9148e0; in the order of the map
    virtual void v53(); virtual void v54(); virtual void v55();
    virtual void GetItemDefinitions(CUtlVector<CEconItemDefinition*>& vecDefs) const; // slot 56: server.dll:0x9bc420 guess: name
    // guess: name. Same body as the SDK's non-virtual GetResetCount below (server.dll:0x148de0 / client.dll:0x666bd0);
    //        readers of the count that hold the concrete schema read the member directly (server.dll:0x9d0c36).
    virtual uint32_t GetSchemaResetCount() const { return m_unResetCount; } // slot 57
    virtual ~CEconItemSchema(); // slot 58: deleting destructor 0x297240, destructor 0x2981c0
    virtual void v59(); virtual void v60();
    virtual void v61();
    // guess: name; slot 62 (+0x1f0): takes the "required_hero" string and returns the 4-byte value stored at
    //        CEconTool_StrangePart +0x48 (server 0x99c4c0)
    virtual int LookupHeroByName(const char* pszHeroName) const;
    virtual CEconItemDefinition* CreateItemDefinition(); // guess: slot 63, client.dll:0x666ee0, server.dll:0x2972c0
    virtual void DeleteItemDefinition(CEconItemDefinition* pItem); // guess: slot 64, server 0x2972f0
    virtual class CEconStyleInfo* CreateStyleInfo();                // slot 65 (+0x208) // src: guess
    virtual void DeleteStyleInfo(class CEconStyleInfo* pStyleInfo); // slot 66 (+0x210) // src: guess - server.dll:0x9bcc01, client.dll:0x9152e1
    virtual void v67();
    // slots 68 to 71 are empty here. guess: name (slot 68 is told the index of each created test item, client.dll:0x9122f8)
    virtual void OnTestItemCreated(item_definition_index_t unDefIndex);
    virtual void OnTestItemDeleted(item_definition_index_t unDefIndex); // client.dll:0x9123c3
    virtual void OnTestItemSetCreated(const char* pszSetName);          // client.dll:0x912d80
    virtual void OnTestItemSetDeleted(const char* pszSetName);          // client.dll:0x9134ff
    virtual void Reset(); // slot 72: server.dll:0x9af270
    // slot 73: public TF2 name (a static function there); server.dll:0x9b7960, client.dll:0x910180
    virtual int CalculateNumberOfConcreteItems(const CEconItemDefinition* pItemDef);
    virtual bool BInitBundles(CUtlVector<CUtlString>* pVecErrors); // slot 74: server.dll:0x9b4780, client.dll:0x90cfa0; guess: name (resolves bundle items and checks for circular references)
    virtual void v75();
    virtual bool BInitSchema(KeyValues* pKVRawDefinition, CUtlVector<CUtlString>* pVecErrors = nullptr); // slot 76: server.dll:0x9affd0

    // src: guess - default-item cleanup also inlined in CEconItemSystem destruction (server 0x9c07f7).
    void DeleteDefaultItemDefinition()
    {
        if (m_pDefaultItemDefinition)
        {
            DeleteItemDefinition(m_pDefaultItemDefinition);
            m_pDefaultItemDefinition = nullptr;
        }
    }
    void PurgeItemDefinitions(); // guess: server 0x296db0, client 0x667150

    // src: public SDK 2013 (non-virtual there and here)
    uint32_t GetResetCount() const { return m_unResetCount; }
    bool BGetItemQualityFromName(const char* pchName, uint8_t* nQuality) const; // server.dll:0x9bbaf0
    const CEconItemQualityDefinition* GetQualityDefinition(int nQuality) const;
    const attachedparticlesystem_t* GetAttributeControlledParticleSystemByName(const char* pszName) const;
    const CEconItemQualityDefinition* GetQualityDefinitionByName(const char* pszDefName) const;
    bool BGetItemRarityFromName(const char* pchName, uint8_t* nRarity) const; // server.dll:0x9bba10
    const CEconItemRarityDefinition* GetRarityDefinition(int nRarity) const;
    const CEconItemRarityDefinition* GetRarityDefinitionByName(const char* pszDefName) const;
    // src: public TF2 econ_item_schema.h CEconItemSchema::GetHandleForTag; server.dll:0x9b96c0
    econ_tag_handle_t GetHandleForTag(const char* pszTagName);
    // guess: name; expanded in CGCUpdateItemSchema::OnHTTPCompleted (public TF2 MaybeInitFromBuffer starts with it)
    void SetDelayedSchemaData(class IDelayedSchemaData* pDelayedSchemaData);
    const CEconItemDefinition* GetItemDefinition(uint32_t nDefIndex, bool bFallback) const; // src: client.dll:0x914ca0
    const CEconItemAttributeDefinition* GetAttributeDefinitionByName(const char* pszName) const; // src: client.dll:0x914f60

    bool BInitBinaryBuffer(CUtlBuffer& buffer, CUtlVector<CUtlString>* pVecErrors = nullptr); // server.dll:0x9af9d0 public SDK 2013 name
    bool BInitTextBuffer(CUtlBuffer& buffer, CUtlVector<CUtlString>* pVecErrors = nullptr);   // server.dll:0x9afbc0 public SDK 2013 name
    bool BInitPrefabs(KeyValues* pKVPrefabs, CUtlVector<CUtlString>* pVecErrors);             // server.dll:0x9b1ef0 public SDK 2013 name
    bool BInitItemSets(KeyValues* pKVItemSets, CUtlVector<CUtlString>* pVecErrors);           // server.dll:0x9b5590 public SDK 2013 name
    bool BInitArmory(KeyValues* pKVArmory, CUtlVector<CUtlString>* pVecErrors);               // server.dll:0x9bb420 / client.dll:0x913b00; guess: name
    uint32_t GetVersion() const { return m_unVersion; }
    bool BGCPostSchemaInitStartupChecks(CUtlVector<CUtlString>* pVecErrors) const; // server.dll:0x9bc9b0 (name in its error text)
    CEconItemDefinition* FindItemDefinitionByName(const CUtlSymbolLarge& sName) const; // server.dll:0x9bc6c0 guess: name
    const CEconColorDefinition* GetColorDefinitionByName(const char* pszDefName) const; // public SDK 2013 name
    const ItemPartner_t* GetPartnerDefinition(int ePartnerType, uint32_t unID) const; // server.dll:0x9bc320, client.dll:0x914a00 guess: name

    // src: public SDK 2013 attr_type_t (16-byte elements: BInitAttributeTypes server.dll:0x9b1460 grows the vector
    //      with element size 0x10; Reset deletes m_pAttrType)
    struct attr_type_t {
        CUtlSymbolLarge m_sName;                 // interned type name ("uint32", "float", "string", ...)
        const ISchemaAttributeType* m_pAttrType;
    };

    CUtlVector<attr_type_t> m_vecAttributeTypes;                 // +0x08
    CUtlHashMapLarge<item_definition_index_t, CEconItemDefinition*> m_mapItems; // +0x20 (Find gets the address of the index argument, client.dll:0x914ce3)
    uint8_t m_unSchemaKind;        // +0x78 guess: name unknown; the constructor stores 4, CDACItemSchema's 0
    uint32_t m_unResetCount;       // +0x7c
    KeyValues* m_pKVRawDefinition; // +0x80
    bool m_bOwnsKVRawDefinition;   // +0x88 guess: name (set next to the pointer by BInit when it loaded the file)
    uint32_t m_unVersion;          // +0x8c guess: SDK name by position (constructor 0)
    // src: public SDK 2013 names by position; BInitGameInfo server.dll:0x9b0fb0 ("first_valid_class",
    //      "last_valid_class", "first_valid_item_slot", "last_valid_item_slot") fills them, Reset clears the five
    uint32_t m_unFirstValidClass;     // +0x90
    uint32_t m_unLastValidClass;      // +0x94
    uint32_t m_unFirstValidItemSlot;  // +0x98
    uint32_t m_unLastValidItemSlot;   // +0x9c
    uint32_t m_unNumItemPresets;      // +0xa0 guess: SDK name by position
    CUtlMap<int, CEconItemRarityDefinition, int, CDefLess<int> > m_mapRarities;   // +0xa8
    CUtlMap<int, CEconItemQualityDefinition, int, CDefLess<int> > m_mapQualities; // +0xd8
    // src: guess - member names from the parser strings and layout above. The key and element types are the ones that the shipped modules
    // store in CUtlRBTree<...>::NewNode ("name at" = the instruction that loads the stored name, server.dll / client.dll); the parser that
    // inserts into the member ties a name to it. Members without such a line have a guessed type.
    // Numeric maps use the inline less functor. String maps use the comparison
    // function installed by the schema constructor at server 0x9ada14.
    template<class K, class V> using DefinitionMap = CUtlMap<K, V, int, CDefLess<K>>;
    template<class V> using NameMap = CUtlMap<const char*, V, int>;

    DefinitionMap<int, autograph_t> m_mapAutographs; // +0x108; name at 0x9d2762 / 0x929842, parser server.dll:0x9b5e50
    CUtlHashMapLarge<CUtlSymbolLarge, CEconItemDefinition*> m_mapItemsByName; // +0x138 guess: name; keyed by the definition name symbol (server.dll:0x9bc6c0)
    CEconItemDefinition* m_pDefaultItemDefinition; // +0x190
    DefinitionMap<int, CEconItemAttributeDefinition> m_mapAttributes; // +0x198; name at 0x9d29df / 0x929abf, parser server.dll:0x9b3c70
    DefinitionMap<int, AssetModifier_t> m_mapAssetModifiers; // +0x1c8; name at 0x9d2d06 / 0x929de6, parser server.dll:0x9b67d0
    // name at 0x9d2fa3 / 0x92a083; one parser fills both from the "partners" block (server.dll:0x9b6f60)
    DefinitionMap<uint32_t, ItemPartner_t> m_mapTeams;        // +0x1f8
    DefinitionMap<uint32_t, ItemPartner_t> m_mapCorporations; // +0x228
    DefinitionMap<CEconSchemaSymbol, CEconItemSetDefinition*> m_mapItemSets; // +0x258 (NewNode client.dll:0x92a1a0; "item set %s already exists")
    DefinitionMap<int, CEconItemDefinition*> m_mapBaseItems;
    CUtlDict<CEconLootListDefinition, int> m_mapLootLists; // +0x2b8; a dictionary: its Find tests the name first (server.dll:0x29705a)
    CUtlVector<CEconLootListDefinition*> m_vecLootLists;
    NameMap<CEconLootListDefinition*> m_mapRevolvingLootLists;
    DefinitionMap<int, CUtlString> m_mapItemNames;
    DefinitionMap<int, attachedparticlesystem_t> m_mapParticleSystems; // +0x360; name at 0x9d3493 / 0x92a573, parser server.dll:0x9b7ca0
    CUtlVector<class CEconEquipRegion> m_vecEquipRegions; // +0x390
    DefinitionMap<CUtlSymbolLarge, uint64_t> m_mapEquipRegionMasks;
    DefinitionMap<CUtlSymbolLarge, uint64_t> m_mapEquipRegionConflicts;
    uint64_t m_unEquipRegionMask;
    DefinitionMap<CEconSchemaSymbol, KeyValues*> m_mapPrefabs; // +0x410; name at 0x9d3713 / 0x92a7f3, parser server.dll:0x9b1ef0
    CUtlVector<CEconColorDefinition*> m_vecColors;
    DefinitionMap<int, CEconSoundMaterialDefinition> m_mapSoundMaterials; // +0x458; name at 0x9d3973 / 0x92aa53, parser server.dll:0x9b2e70
    CUtlDict<econ_tag_handle_t, int> m_mapTags; // +0x488; ~CEconItemSchema calls its RemoveAll, server.dll:0x297ee0
    DefinitionMap<uint32_t, kill_eater_score_type_t> m_mapKillEaterScoreTypes; // +0x4b8; name at 0x9d3bf9 / 0x92acd9, parser server.dll:0x9b85a0
    DefinitionMap<item_definition_index_t, item_definition_index_t> m_mapMarketRemaps; // +0x4e8; name at 0x9d3ef7 / 0x92afd7, parser server.dll:0x9b9240
    NameMap<CUtlVector<CItemLevelingDefinition>*> m_mapItemLevels; // +0x518; name at 0x9d58b8 / 0x92db38, parser server.dll:0x9b8030
#ifdef CLIENT_DLL
    // Client ctor 0x906539 initializes a tree with inline less between the
    // string maps. Destructor 0x666546 calls 0x6ad870 (node stride 0x1c).
    // src: client.dll:0xe6374 (search with the price id of an item definition and the wallet currency; the value is formatted as
    //      a price). guess: names
    struct ItemPriceKey_t {
        uint32_t m_unPriceID;
        int32_t m_eCurrency;
        bool operator<(const ItemPriceKey_t& rhs) const {
            return m_eCurrency == rhs.m_eCurrency ? m_unPriceID < rhs.m_unPriceID : m_eCurrency < rhs.m_eCurrency;
        }
    };
    DefinitionMap<ItemPriceKey_t, uint32_t> m_mapItemPrices;
#endif
    // server.dll +0x548..+0x5d8 (client +0x578..+0x608); name at 0x9d5b13 / 0x92dd93, parser server.dll:0x9bb420 / client.dll:0x913b00
    CUtlDict<CEconSchemaSymbol, int> m_mapArmoryItemTypes;
    CUtlDict<CEconSchemaSymbol, int> m_mapArmoryItemClasses;
    CUtlDict<CEconSchemaSymbol, int> m_mapArmoryAttributes;
    CUtlDict<CEconSchemaSymbol, int> m_mapArmoryItems;
    class IDelayedSchemaData* m_pDelayedSchemaData; // +0x608 public TF2 name: replaced by the HTTP answer, server.dll:0x9c1977
    CUtlVector<CEconItemDefinition*> m_vecItemDefinitions;
    bool m_bSchemaInitialized;
    DefinitionMap<item_definition_index_t, KeyValues*> m_mapTestItems; // values: deleteThis client.dll:0x9121e1, NewNode 0x92b0c0
    CUtlDict<CEconItemSetDefinition*, int> m_mapTestItemSets; // guess: name ("test item set %s already exists", client.dll:0x912a4b)
};
static_assert(offsetof(CEconItemSchema, m_vecAttributeTypes) == 0x08, "m_vecAttributeTypes offset");
static_assert(offsetof(CEconItemSchema, m_mapItems) == 0x20, "m_mapItems offset");
static_assert(offsetof(CEconItemSchema, m_unSchemaKind) == 0x78, "m_unSchemaKind offset");
static_assert(offsetof(CEconItemSchema, m_unResetCount) == 0x7c, "m_unResetCount offset");
static_assert(offsetof(CEconItemSchema, m_pKVRawDefinition) == 0x80, "m_pKVRawDefinition offset");
static_assert(offsetof(CEconItemSchema, m_mapRarities) == 0xa8, "m_mapRarities offset");
static_assert(offsetof(CEconItemSchema, m_mapQualities) == 0xd8, "m_mapQualities offset");
static_assert(offsetof(CEconItemSchema, m_pDefaultItemDefinition) == 0x190, "default item");
#ifdef CLIENT_DLL
static_assert(offsetof(CEconItemSchema, m_mapItemPrices) == 0x548, "client item prices");
static_assert(offsetof(CEconItemSchema, m_mapTestItemSets) == 0x690, "client test item sets");
static_assert(sizeof(CEconItemSchema) == 0x6c0, "client CEconItemSchema size");
#else
static_assert(offsetof(CEconItemSchema, m_mapTestItemSets) == 0x660, "test item sets");
static_assert(sizeof(CEconItemSchema) == 0x690, "CEconItemSchema size");
#endif
