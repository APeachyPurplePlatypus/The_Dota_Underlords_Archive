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
    const CEconItemVisuals* GetVisuals() const { return m_pVisuals; }
    int GetNumStyles() const { return GetVisuals()->GetNumStyles(); }
    const CEconStyleInfo* GetStyleInfo(style_index_t unStyle) const { return GetVisuals()->GetStyleInfo(unStyle); }
    int GetSkin() const { return m_pVisuals->m_iSkin; }
    int GetDefaultLoadoutSlot() const { return m_iDefaultLoadoutSlot; }

    uint8_t m_Opaque1a0[0x34];     // +0x1a0..+0x1d4 // RULE-EXCEPTION: filler-member, opaque item definition fields before m_bIsTalent
    bool m_bIsTalent;              // +0x1d4 guess: name (client.dll:0x1d69c8, an underlord talent)
    CUtlString m_strTalentAbility; // +0x1d8 guess: name; the ability of the talent (client.dll:0x1d69d5)
    uint8_t m_Opaque1e0[0x20];     // +0x1e0..+0x200 // RULE-EXCEPTION: filler-member, opaque item definition fields before m_strTalentName
    CUtlString m_strTalentName;    // +0x200 guess: name; compared with the name an ability tooltip shows (client.dll:0x22422d)
};

static_assert(offsetof(CDACItemDefinition, m_strTalentAbility) == 0x1d8, "CDACItemDefinition::m_strTalentAbility");
static_assert(offsetof(CDACItemDefinition, m_strTalentName) == 0x200, "CDACItemDefinition::m_strTalentName");

// src: public TF2 econ_item_system.h GetItemSchema()
inline CEconItemSchema* GetItemSchema() { return ItemSystem()->GetItemSchema(); }

inline const CDACItemDefinition* CEconItemView::GetStaticData() const {
    const CEconItemDefinition* pRet = GetItemSchema()->GetItemDefinition(m_iItemDefinitionIndex, false);
    const CDACItemDefinition* pTypedRet = dynamic_cast<const CDACItemDefinition*>(pRet);
    return pTypedRet;
}
