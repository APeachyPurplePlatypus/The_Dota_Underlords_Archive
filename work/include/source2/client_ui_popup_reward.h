#pragma once
// src: RTTI .?AVCDAC_UI_Popup_Reward@@ (vtable client.dll:0xd411c8), 0x60 bytes (deleting destructor client.dll:0x1ce460)
#include <stddef.h>
#include <stdint.h>

#include "client_ui_popup.h"
#include "econ_item_definition_index.h"
#include "tier1/utlvector.h"

class CDAC_UI_Popup_Reward : public CUI_Popup {
public:
    virtual ~CDAC_UI_Popup_Reward() override; // src: client.dll:0x1ce460
    bool ShowNextReward();                    // src: client.dll:0x1ce5a0; guess: name (removes the shown reward from the queue)
    void ShowReward(int32_t nItemDefIndex);   // src: client.dll:0x1ce730; guess: name
    void PlayMusicStinger();                  // src: client.dll:0x1ce6e0 (slot 79) guess: name
    void OnPopupClosed();                     // src: client.dll:0x1ce650 (slot 80) guess: name, dispatches "DACRewardPopupClosed"

    bool OnEquip();                           // src: client.dll:0x1ce4c0, job "CDAC_UI_EquipControl::EquipLoadoutItem"; guess: name

    item_definition_index_t m_unItemDefIndex; // +0x58 the shown reward (client.dll:0x1ce4c0)
};
static_assert(sizeof(CDAC_UI_Popup_Reward) == 0x60, "CDAC_UI_Popup_Reward size");

extern CDAC_UI_Popup_Reward* g_pActivePopupReward; // src: client.dll:0x1131f38

// guess: type and member names. 8-byte element of the queue; client.dll:0x1ceb20 appends it.
struct RewardPopupEntry_t {
    int32_t m_nItemDefIndex; // +0x00
    bool m_bUnk04;           // +0x04 the second argument of client.dll:0x1ceb20
};
extern CUtlVector<RewardPopupEntry_t> g_vecRewardPopupQueue; // src: client.dll:0x1147928 guess: name
