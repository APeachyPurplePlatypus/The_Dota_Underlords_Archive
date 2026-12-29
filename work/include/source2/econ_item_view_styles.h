#pragma once
// src: RTTI (.?AVCDACItemDefinition@@ : .?AVCEconItemDefinition@@, .?AVCEconStyleInfo@@ in server.dll & client.dll);
//      public TF2 econ_item_view.cpp / econ_item_schema.h (GetStaticData, GetNumStyles, GetStyleInfo, GetStyle).
// Styles of an item definition as CEconItemView reads them. econ_tools_g10.h declares CEconStyleInfo as opaque data; do not
// include the two together.

#include "source2/econ_item_def.h"
#include "source2/econ_item_system.h"
#include "source2/server_econ_item_view.h"

// ---- CEconStyleInfo (sizeof 0x80; members after +0x58 are not declared) ----
class CEconStyleInfo {
public:
    virtual ~CEconStyleInfo();
    virtual bool BInitFromKV(KeyValues* pKV, CUtlVector<CUtlString>* pVecErrors); // slot 1 (+0x08); guess: public TF2 CEconStyleInfo::BInitFromKV
    virtual void Precache(struct CEntityPrecacheContext* pContext) const; // slot 2 (+0x10): called by CEconItemDefinition::Precache (server.dll:0x9a7030, client.dll:0x8ff6a0)

    int GetSkin() const { return m_iSkin; }
    const char* GetPlayerDisplayModel() const { return m_pszPlayerDisplayModel; }

    int32_t m_nReserved08;               // +0x08
    int32_t m_iSkin;                     // +0x0c public TF2 name m_iSkins
    const char* m_pszReserved10;         // +0x10
    const char* m_pszName;               // +0x18 public TF2 name; the localisation token, client.dll:0x8e9b19
    const char* m_pszPlayerDisplayModel; // +0x20 public TF2 name m_pszBasePlayerDisplayModel, guess: position from the reader
    void* m_pReserved28;                 // +0x28
    // what unlocks the style; none of the three set = always available (server.dll:0x9c7f95). guess: names
    int32_t m_nUnlockPrice;              // +0x30
    const char* m_pszReserved38;         // +0x38
    const char* m_pszUnlockItem;         // +0x40
    void* m_pReserved48;                 // +0x48
    const char* m_pszUnlockAttribute;    // +0x50

    bool IsAlwaysUnlocked() const { return !m_nUnlockPrice && !m_pszUnlockItem && !m_pszUnlockAttribute; } // guess: name
};
static_assert(offsetof(CEconStyleInfo, m_iSkin) == 0x0c, "CEconStyleInfo::m_iSkin");
static_assert(offsetof(CEconStyleInfo, m_pszPlayerDisplayModel) == 0x20, "CEconStyleInfo::m_pszPlayerDisplayModel");

class CDACItemDefinition : public CEconItemDefinition {
public:
    virtual ~CDACItemDefinition() override; // src: client.dll:0x6a77a0
    const CEconItemVisuals* GetVisuals() const { return m_pVisuals; }
    int GetNumStyles() const { return GetVisuals()->m_pStyles ? GetVisuals()->m_pStyles->Count() : 0; }
    const CEconStyleInfo* GetStyleInfo(style_index_t unStyle) const { return GetVisuals()->GetStyleInfo(unStyle); }
    int GetSkin() const { return m_pVisuals->m_iSkin; }
    int GetDefaultLoadoutSlot() const { return m_iDefaultLoadoutSlot; }

    // Members from the keys that the loader reads (client.dll:0x6a79a0). guess: names, after the keys
    int32_t m_nGlobalLoadoutSlot;           // +0x1a0 "global_loadout_slot"
    CUtlVector<CUtlString> m_vecUsedByHeroes; // +0x1a8 "used_by_heroes", the names of its subkeys
    const char* m_pszItemSlot;              // +0x1c0 "item_slot"
    int32_t m_nMobilePriceUSCents;          // +0x1c8 "mobile_price_us_cents"
    uint32_t m_unCreditGrantAmount;         // +0x1cc "credit_grant_amount", at most 10000
    bool m_bParticlesIgnoreSimplifyView;    // +0x1d0 "particles_ignore_simplify_view"
    uint16_t m_unEventID;                   // +0x1d2 "event_id"
    bool m_bIsTalent;                       // +0x1d4 "talent_enabled"; an underlord talent (client.dll:0x1d69c8)
    CUtlString m_strTalentAbility;          // +0x1d8 "talent_ability_enable"; the ability of the talent (client.dll:0x1d69d5)
    CUtlString m_strTalentPrereq;           // +0x1e0 "talent_prereq"
    const char* m_pszPanoramaClass;         // +0x1e8 "panorama_class"
    const char* m_pszDialogVariableName;    // +0x1f0 "dialog_variable_name"
    CUtlString m_strTalentClass;            // +0x1f8 "talent_class"
    CUtlString m_strTalentName;             // +0x200 "talent_ability"; compared with the name an ability tooltip shows (client.dll:0x22422d)
    CUtlString m_strSoundEvent;             // +0x208 "sound_event"
    KeyValues* m_pTalentData;               // +0x210 "talent_data", a copy owned by the definition
    float m_flModelScale;                   // +0x218 "model_scale"
    int32_t m_nClicksToDestroy;             // +0x21c "clicks_to_destroy"
    int32_t m_nMapLimit;                    // +0x220 "map_limit"
    float m_flClickCooldown;                // +0x224 "click_cooldown"
    CUtlVector<CUtlString> m_vecPropKeywords; // +0x228 "prop_keywords", separated by semicolons
    uint8_t m_nUsedByUnderlord;             // +0x240 "used_by_underlord": 1 anessix, 2 jull, 3 enno, 4 hobgen
    int32_t m_nUnderlordEquipSlot;          // +0x244 "underlord_equip_slot": 1 skin, 2 victory_dance
    int32_t m_nRank;                        // +0x248 "rank"
    int32_t m_nIngameItemID;                // +0x24c "ingame_item_id"
};

static_assert(offsetof(CDACItemDefinition, m_strTalentAbility) == 0x1d8, "CDACItemDefinition::m_strTalentAbility");
static_assert(offsetof(CDACItemDefinition, m_strTalentName) == 0x200, "CDACItemDefinition::m_strTalentName");
static_assert(offsetof(CDACItemDefinition, m_vecPropKeywords) == 0x228, "CDACItemDefinition::m_vecPropKeywords");
static_assert(offsetof(CDACItemDefinition, m_nIngameItemID) == 0x24c, "CDACItemDefinition::m_nIngameItemID");

// src: public TF2 econ_item_system.h GetItemSchema()
inline CEconItemSchema* GetItemSchema() { return ItemSystem()->GetItemSchema(); }

class IModelResourcePrecacher;
void PrecacheParticleFolder(const char* pszFolder, IModelResourcePrecacher* pManifest); // src: server.dll:0x915e90

inline const CDACItemDefinition* CEconItemView::GetStaticData() const {
    const CEconItemDefinition* pRet = GetItemSchema()->GetItemDefinition(m_iItemDefinitionIndex, false);
    const CDACItemDefinition* pTypedRet = dynamic_cast<const CDACItemDefinition*>(pRet);
    return pTypedRet;
}
