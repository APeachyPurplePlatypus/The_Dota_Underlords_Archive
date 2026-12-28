#pragma once
// src: RTTI .?AVCDAC_DB_Control_BattlePass_RewardLine@@, factory client.dll:0x0955f0 (0x1e8 bytes), constructor 0x096220 (layout
//      dac_db_control_battlepass_rewardline). guess: member and method names; the reward groups are the children of the scroll list
//      (panel ids "RewardsGroup", class "Selected" in 0x99d10).
#include <stddef.h>
#include <stdint.h>

#include "econ_item_definition_index.h"
#include "panorama/panel2d.h"
#include "tier1/utlhashmap.h"
#include "tier1/utlvector.h"

namespace panorama { class CMagnifingScrollList; }

struct BattlePassRewardItem_t {
    uint32_t m_nItemDefIndex; // +0x00 compared with the selected item
    uint32_t m_nUnk4;         // +0x04 not read yet
    uint64_t m_ulUnk8;        // +0x08 not read yet
};
static_assert(sizeof(BattlePassRewardItem_t) == 0x10, "BattlePassRewardItem_t size");

struct BattlePassRewardGroup_t {
    CUtlVector<BattlePassRewardItem_t> m_vecItems; // +0x00
    int32_t m_nUnk18;                              // +0x18 not read yet
    int32_t m_nLevel;                              // +0x1c guess: name
};
static_assert(sizeof(BattlePassRewardGroup_t) == 0x20, "BattlePassRewardGroup_t size");

class CDAC_DB_Control_BattlePass_RewardLine : public panorama::CPanel2D {
public:
    bool OnScrollPrevious();                              // src: client.dll:0x97b40 event "DACBattlePassScrollPrevious"
    bool OnScrollNext();                                  // src: client.dll:0x97c80 event "DACBattlePassScrollNext"
    bool OnScrollToItem(uint32_t nItemDefIndex);          // src: client.dll:0x98060 event "DACBattlePassScrollToItem"
    bool OnScrollToRewardContainerIndex(int nGroup);      // src: client.dll:0x981a0 event "DACBattlePassScrollToRewardContainerIndex"

    bool OnRewardLineItemDestroyed(const panorama::CPanelPtr<panorama::CPanel2D>& hItem); // src: client.dll:0x973e0 event "DACRewardLineItemDestroyed"

    // guess: name. Moves the progress panel into the item, or takes it out for an empty handle.
    void SetProgressPanelItem(const panorama::CPanelPtr<panorama::CPanel2D>& hItem); // src: client.dll:0x97500
    void SetShowProgressPanel(bool bShow);                // src: client.dll:0x972c0; guess: name
    void SetDisplayedXp(int nXp);                         // expanded in client.dll:0xe1240 and 0xe17d0; guess: name
    void DisplayXp(int nXp);                              // expanded in client.dll:0xe1240 and 0xe17d0; guess: name
    void AnimateToXp(int nXp);                            // expanded in client.dll:0xe1240; guess: name
    int FindGroupOfItem(item_definition_index_t nItemDefIndex); // src: client.dll:0x9a3d0
    void SetSelectedPanel(int nGroup, int nItem);         // src: client.dll:0x99d10
    void ShowSelectedItem(uint32_t nItemDefIndex, int nLevel); // src: client.dll:0x9b480, called by SetSelectedPanel; guess: name

    // Selects the item in the group, or the group's first item. src: inline in client.dll:0x97b40, 0x97c80 and 0x98060
    void SelectItem(int nGroup, uint32_t nItemDefIndex);

    uint64_t m_ulUnk20;                                   // +0x20 constructor 0
    panorama::CMagnifingScrollList* m_pScrollList;        // +0x28
    uint64_t m_ulUnk30;                                   // +0x30 constructor 0
    CUtlVector<BattlePassRewardGroup_t> m_vecGroups;      // +0x38
    CUtlHashMap<item_definition_index_t, int> m_mapUnk50;       // +0x50 not read yet; same constructor stores as the next one
    CUtlHashMap<item_definition_index_t, int> m_mapItemToGroup; // +0xa8 guess: name
    CUtlHashMap<item_definition_index_t, int> m_mapUnk100;      // +0x100 not read yet
    int32_t m_nUnk158;                                    // +0x158 not read yet
    int32_t m_nSelectedGroup;                             // +0x15c
    int32_t m_nSelectedItem;                              // +0x160 index in the group
    uint32_t m_nSelectedItemDefIndex;                     // +0x164
    int32_t m_nSelectedLevel;                             // +0x168 guess: name
    int32_t m_nUnk16C;                                    // +0x16c not read yet
    uint64_t m_aUnk170[5];                                // +0x170 not read yet
    int32_t m_nStartXp;                                   // +0x198 guess: name; the level points before the animation
    int32_t m_nTargetXp;                                  // +0x19c guess: name; the level points after the animation
    int32_t m_nUnk1A0;                                    // +0x1a0 not read yet
    int32_t m_nDisplayedXp;                               // +0x1a4 guess: name
    float m_flXpAnimationStartTime;                       // +0x1a8 guess: name; -1 without an animation
    bool m_bUnk1AC;                                       // +0x1ac not read yet
    bool m_bHasItemInspector;                             // +0x1ad guess: name (0x9b63f)
    panorama::CPanel2D* m_pItemInspectorSnippet;          // +0x1b0 guess: name (0x9b480)
    uint64_t m_aUnk1B8[4];                                // +0x1b8 not read yet
    panorama::CPanelPtr<panorama::CPanel2D> m_hProgressPanel; // +0x1d8 guess: name (0x973e0)
    bool m_bShowProgressPanel;                            // +0x1e0 guess: name (0x972c0)
};
static_assert(offsetof(CDAC_DB_Control_BattlePass_RewardLine, m_vecGroups) == 0x38, "CDAC_DB_Control_BattlePass_RewardLine::m_vecGroups");
static_assert(offsetof(CDAC_DB_Control_BattlePass_RewardLine, m_mapItemToGroup) == 0xa8, "CDAC_DB_Control_BattlePass_RewardLine::m_mapItemToGroup");
static_assert(offsetof(CDAC_DB_Control_BattlePass_RewardLine, m_nSelectedGroup) == 0x15c, "CDAC_DB_Control_BattlePass_RewardLine::m_nSelectedGroup");
static_assert(offsetof(CDAC_DB_Control_BattlePass_RewardLine, m_bHasItemInspector) == 0x1ad, "CDAC_DB_Control_BattlePass_RewardLine::m_bHasItemInspector");
static_assert(offsetof(CDAC_DB_Control_BattlePass_RewardLine, m_hProgressPanel) == 0x1d8, "CDAC_DB_Control_BattlePass_RewardLine::m_hProgressPanel");
static_assert(sizeof(CDAC_DB_Control_BattlePass_RewardLine) == 0x1e8, "CDAC_DB_Control_BattlePass_RewardLine size");
