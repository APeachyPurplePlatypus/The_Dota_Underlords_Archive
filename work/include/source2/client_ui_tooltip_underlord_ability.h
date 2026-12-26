#pragma once
// CDAC_UI_Tooltip_UnderlordAbility (moved here from client_ui_dac_tooltips.h, so that a source can use it together with the
// generated dac_gamemessages.pb.h).
#include "client_player_slot.h"
#include "panorama_tooltip_base.h"

// src: RTTI .?AVCDAC_UI_Tooltip_UnderlordAbility@@, str "file://{resources}/layout/tooltips/tooltip_underlord_ability.xml"
class CDAC_UI_Tooltip_UnderlordAbility : public CUI_Tooltip_Base {
public:
    virtual ~CDAC_UI_Tooltip_UnderlordAbility() {}
    CDAC_UI_Tooltip_UnderlordAbility(panorama::CPanel2D* pParent, const char* pchID) : CUI_Tooltip_Base(pParent, pchID) {
        m_pContents->m_pPanel->BLoadLayout("file://{resources}/layout/tooltips/tooltip_underlord_ability.xml", false, false);
    }
    // src: client.dll:0x224030 (stores the name at +0x40 and the slot at +0x48, then fills the ability text); guess: name
    void SetAbility(const char* pchAbility, PlayerSlot_t nPlayerSlot);

    CUtlString m_strAbility;    // +0x40 guess: name
    PlayerSlot_t m_nPlayerSlot; // +0x48
    uint8_t m_unUnderlordID = 0; // +0x49 key "underlord_id" of the ability (client.dll:0x22411a)
    bool m_bHasManaCost = false; // +0x4a guess: name (constructed false)
    bool m_bDirty = true;        // +0x4b guess: name (constructed true)
};
static_assert(offsetof(CDAC_UI_Tooltip_UnderlordAbility, m_nPlayerSlot) == 0x48, "CDAC_UI_Tooltip_UnderlordAbility::m_nPlayerSlot");
static_assert(sizeof(CDAC_UI_Tooltip_UnderlordAbility) == 0x50, "CDAC_UI_Tooltip_UnderlordAbility size");
