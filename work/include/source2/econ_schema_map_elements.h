#pragma once
// Elements of the maps of CEconItemSchema (econ_item_schema.h still names some of them by guess).
// src: the type names and the maps are stored in CUtlRBTree<...>::NewNode, for example "CUtlRBTree<struct CUtlMap<int,struct autograph_t,
//      int,class CDefLess<int> >::Node_t, ...>" (server.dll:0x9d2610), "CUtlMap<unsigned int,struct ItemPartner_t, ...>" (0x9d2e30) and
//      "CUtlMap<unsigned int,struct kill_eater_score_type_t, ...>" (0x9d3aa0). The parsers named below fill the maps.
#include <stdint.h>

#include "tier1/utlvector.h"
#include "tier1_containers.h" // CUtlSymbolLarge

// public SDK tier1/utlvector.h, a vector that may be copied as a member. guess: the copy goes through operator=, whose test for
// self-assignment is in the shipped code (server.dll:0x9ca9d7); the 2013 SDK uses CopyArray here.
template <class T>
class CCopyableUtlVector : public CUtlVector<T> {
public:
    CCopyableUtlVector() {}
    CCopyableUtlVector(const CCopyableUtlVector& vec) { CUtlVector<T>::operator=(vec); }
};

// guess: name; one entry of the "levels" block
struct autograph_level_t {
    int m_nLevel;                    // +0x00
    CUtlSymbolLarge m_sIconPath;     // +0x08
    CUtlSymbolLarge m_sNameModifier; // +0x10
};
static_assert(sizeof(autograph_level_t) == 0x18, "autograph_level_t size");

// CEconItemSchema +0x108. src: field names from the keys that the parser server.dll:0x9b5e50 reads at 0x9b5f12..0x9b6332 ("autograph",
//      "workshoplink", "language", "event_id", "levels", "icon_path", "name_modifier")
struct autograph_t {
    autograph_t(const autograph_t& other); // src: server.dll:0x9ca990, client.dll:0x920ee0

    CUtlSymbolLarge m_sName;                           // +0x00
    CUtlSymbolLarge m_sWorkshopLink;                   // +0x08
    int m_nLanguage;                                   // +0x10
    int m_nEventID;                                    // +0x14
    CCopyableUtlVector<autograph_level_t> m_vecLevels; // +0x18
    CUtlSymbolLarge m_sIconPath;                       // +0x30
    CUtlSymbolLarge m_sNameModifier;                   // +0x38
};
static_assert(sizeof(autograph_t) == 0x40, "autograph_t size");

// CEconItemSchema +0x1f8 ("corporations") and +0x228. src: field names from the keys that the parser server.dll:0x9b6f60 reads and
//      the order in which it fills the node (0x9b7349..0x9b7373)
struct ItemPartner_t {
    CUtlSymbolLarge m_sName;        // +0x00 "name"
    CUtlSymbolLarge m_sIconPath;    // +0x08 "icon_path"
    CUtlSymbolLarge m_sSmallIcon;   // +0x10 "small_icon", the icon path if it is missing
    CUtlSymbolLarge m_sImageBanner; // +0x18 "image_banner"
    int m_nInGameItemDef;           // +0x20 "in_game_item_def"
};
static_assert(sizeof(ItemPartner_t) == 0x28, "ItemPartner_t size");

// CEconItemSchema +0x4b8. src: parser server.dll:0x9b85a0 ("type_name", "level_data", "in_game_display_interval",
//      "in_game_display_all_teams", "works_in_turbo_mode", "use_max_instead_of_increment", "required_hero", "challenge_instance",
//      "use_level_data"); layout from the element copy in NewNode (0x9d3aa0): three pointers, two ints, a short and six bits.
//      guess: which key belongs to which member, except for the first two
struct kill_eater_score_type_t {
    CUtlSymbolLarge m_sTypeName;     // +0x00
    CUtlSymbolLarge m_sLevelData;    // +0x08
    CUtlSymbolLarge m_sUnk10;        // +0x10
    int m_nUnk18;                    // +0x18
    int m_nUnk1C;                    // +0x1c
    uint16_t m_unUnk20;              // +0x20
    uint8_t m_bUnk22_0 : 1;          // +0x22
    uint8_t m_bUnk22_1 : 1;
    uint8_t m_bUnk22_2 : 1;
    uint8_t m_bUnk22_3 : 1;
    uint8_t m_bUnk22_4 : 1;
    uint8_t m_bUnk22_5 : 1;
};
static_assert(sizeof(kill_eater_score_type_t) == 0x28, "kill_eater_score_type_t size");

// CEconItemSchema +0x1c8 (stored name "CUtlMap<int,struct AssetModifier_t,int,class CDefLess<int> >", server.dll:0x9d2bb0). src: the keys
//      that the parser server.dll:0x9b67d0 reads; it creates one object for each "type" and appends it as 8 bytes
class CAssetModifier;
struct AssetModifier_t {
    CUtlSymbolLarge m_sName;                    // +0x00 "name"
    CUtlSymbolLarge m_sLocKey;                  // +0x08 "loc_key"
    CUtlSymbolLarge m_sFile;                    // +0x10 "file"
    CUtlVector<CAssetModifier*> m_vecModifiers; // +0x18 guess: name
};
static_assert(sizeof(AssetModifier_t) == 0x30, "AssetModifier_t size");

// CEconItemSchema +0x360 (stored name "CUtlMap<int,struct attachedparticlesystem_t,int,class CDefLess<int> >", server.dll:0x9d3493).
// src: node size 0x38 (0x20-byte value) from NewNode server.dll:0x9d353c..0x9d3580; public TF2 econ_item_schema.h name.
struct attachedparticlesystem_t {
    attachedparticlesystem_t() : pszSystemName(nullptr), nSystemID(0) {}

    const char* pszSystemName; // +0x00
    int32_t iCustomType;       // +0x08
    int32_t nSystemID;         // +0x0c
    int32_t nAttachmentType;   // +0x10 // src: guess
    int32_t nFlags;            // +0x14 // src: guess
    int32_t nPriority;         // +0x18 // src: guess
    int32_t nParticleReserved; // +0x1c // src: guess
};
static_assert(sizeof(attachedparticlesystem_t) == 0x20, "attachedparticlesystem_t size");

// CEconItemSchema +0x458 (stored name "CUtlMap<int,class CEconSoundMaterialDefinition,...>", server.dll:0x9d3973).
// src: NewNode server.dll:0x9d3800, client.dll:0x92a8e0 (copies members one by one, 0x28 bytes); moved from econ_item_schema_sound_materials.cpp.
class CEconSoundMaterialDefinition {
public:
    const char* GetName() const { return m_pszName ? m_pszName : "unknown"; }

    int32_t m_nID;               // +0x00
    const char* m_pszName;       // +0x08
    const char* m_pszStartSound; // +0x10
    const char* m_pszStopSound;  // +0x18
    void* m_pSoundMeta;          // +0x20
};
static_assert(sizeof(CEconSoundMaterialDefinition) == 0x28, "CEconSoundMaterialDefinition size");

// CEconItemSchema +0x390 (CUtlVector<CEconEquipRegion>; trivially destructible in ~CEconItemSchema server.dll:0x2981c0).
// src: public TF2 econ_item_schema.h CEconEquipRegion; guess: member layout
class CEconEquipRegion {
public:
    CUtlSymbolLarge m_sName; // +0x00
    uint64_t m_unMask;       // +0x08
};
