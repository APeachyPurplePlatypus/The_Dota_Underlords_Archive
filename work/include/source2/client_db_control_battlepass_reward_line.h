#pragma once
// src: RTTI .?AVCDAC_DB_Control_BattlePass_RewardLine@@, factory client.dll:0x0955f0 (0x1e8 bytes), constructor 0x096220 (layout
//      dac_db_control_battlepass_rewardline). guess: member and method names; the reward groups are the children of the scroll list
//      (panel ids "RewardsGroup", class "Selected" in 0x99d10).
#include <stddef.h>
#include <stdint.h>

#include "client_panorama_uievent_factories_ext.h" // EventID_t
#include "econ_item_definition_index.h"
#include "panorama/panel2d.h"
#include "tier1/utlhashmap.h"
#include "tier1/utlhashmaplarge.h"
#include "tier1/utlobjectreference.h"
#include "tier1/utlstring.h"
#include "tier1/utlvector.h"

namespace panorama { class CMagnifingScrollList; }
class CNewParticleEffect;

struct BattlePassRewardItem_t {
    uint32_t m_nItemDefIndex; // +0x00 compared with the selected item
    uint16_t m_unUnk4;        // +0x04 copied by client.dll:0x9a798, meaning unknown
    uint8_t m_unUnk6;         // +0x06 copied by client.dll:0x9a7a1, meaning unknown
    CUtlString m_sUnk8;       // +0x08 copied by client.dll:0x9a7bf, freed by 0xb9b00; meaning unknown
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
    ~CDAC_DB_Control_BattlePass_RewardLine() override;    // src: client.dll:0x96930

    bool OnScrollPrevious();                              // src: client.dll:0x97b40 event "DACBattlePassScrollPrevious"
    bool OnScrollNext();                                  // src: client.dll:0x97c80 event "DACBattlePassScrollNext"
    bool OnScrollToItem(uint32_t nItemDefIndex);          // src: client.dll:0x98060 event "DACBattlePassScrollToItem"
    bool OnScrollToRewardContainerIndex(int nGroup);      // src: client.dll:0x981a0 event "DACBattlePassScrollToRewardContainerIndex"

    bool OnEventDataUpdated(EventID_t nEventID);          // src: client.dll:0x98230 event "DACEventDataUpdated"
    void UpdateDailyChallenges();                         // src: client.dll:0x9acf0; guess: name
    void AddDailyChallenge(int nSlot);                    // guess: name. src: expanded in client.dll:0x9ae4e and 0x9aecf
    void UpdateRewards();                                 // src: client.dll:0x98d40; guess: name
    bool OnRewardLineItemDestroyed(const panorama::CPanelPtr<panorama::CPanel2D>& hItem); // src: client.dll:0x973e0 event "DACRewardLineItemDestroyed"

    // guess: name. Moves the progress panel into the item, or takes it out for an empty handle.
    void SetProgressPanelItem(const panorama::CPanelPtr<panorama::CPanel2D>& hItem); // src: client.dll:0x97500
    void SetShowProgressPanel(bool bShow);                // src: client.dll:0x972c0; guess: name
    void SetDisplayedXp(int nXp);                         // expanded in client.dll:0xe1240 and 0xe17d0; guess: name
    void DisplayXp(int nXp);                              // expanded in client.dll:0xe1240 and 0xe17d0; guess: name
    void AnimateToXp(int nXp);                            // expanded in client.dll:0xe1240; guess: name
    int FindGroupOfItem(item_definition_index_t nItemDefIndex); // src: client.dll:0x9a3d0
    void SetSelectedPanel(int nGroup, int nItem);         // src: client.dll:0x99d10
    void ShowSelectedItem(item_definition_index_t nItemDef, int nLevel); // src: client.dll:0x9b480, called by SetSelectedPanel; guess: name

    // Selects the item in the group, or the group's first item. src: inline in client.dll:0x97b40, 0x97c80 and 0x98060
    void SelectItem(int nGroup, uint32_t nItemDefIndex);

    uint64_t m_ulUnk20;                                   // +0x20 constructor 0
    panorama::CMagnifingScrollList* m_pScrollList;        // +0x28
    panorama::CPanel2D* m_pQuestItemContainer;            // +0x30 child "QuestItemContainer" (0x967c8)
    CUtlVector<BattlePassRewardGroup_t> m_vecGroups;      // +0x38
    CUtlHashMap<item_definition_index_t, int> m_mapUnk50;       // +0x50 not read yet; same constructor stores as the next one
    CUtlHashMap<item_definition_index_t, int> m_mapItemToGroup; // +0xa8 guess: name
    CUtlHashMapLarge<int, CUtlVector<int>> m_mapUnk100;         // +0x100 filled by client.dll:0x9a823 with item indices; the key is a field of the item definition
    EventID_t m_nEventID;                                 // +0x158
    int32_t m_nSelectedGroup;                             // +0x15c
    int32_t m_nSelectedItem;                              // +0x160 index in the group
    uint32_t m_nSelectedItemDefIndex;                     // +0x164
    int32_t m_nSelectedLevel;                             // +0x168 guess: name
    int32_t m_nUnk16C;                                    // +0x16c not read yet
    panorama::CPanel2D* m_pBattlePassLevel;               // +0x170 child "BattlePassLevel" (0x9681d)
    uint8_t m_Opaque178[0x20];                            // +0x178 // RULE-EXCEPTION: filler-member, panorama's scroll region timer data (32 bytes from client.dll:0xb529f0, 0x968be)
    int32_t m_nStartXp;                                   // +0x198 guess: name; the level points before the animation
    int32_t m_nTargetXp;                                  // +0x19c guess: name; the level points after the animation
    int32_t m_nUnk1A0;                                    // +0x1a0 not read yet
    int32_t m_nDisplayedXp;                               // +0x1a4 guess: name
    float m_flXpAnimationStartTime;                       // +0x1a8 guess: name; -1 without an animation
    bool m_bUnk1AC;                                       // +0x1ac keeps the line as it is when the event data change (0x9827f)
    bool m_bHasItemInspector;                             // +0x1ad guess: name (0x9b63f)
    panorama::CPanel2D* m_pItemInspectorSnippet;          // +0x1b0 guess: name (0x9b480)
    CUtlReference<CNewParticleEffect> m_hUnk1B8;          // +0x1b8..+0x1d0 guess: type; the destructor 0x96930 unlinks it from a list at +8 of the object
    void* m_pUnk1B8Self;                                  // +0x1d0 the address of the reference itself, as in client_ui_shop.h (stored at 0x9638e)
    panorama::CPanelPtr<panorama::CPanel2D> m_hProgressPanel; // +0x1d8 guess: name (0x973e0)
    bool m_bShowProgressPanel;                            // +0x1e0 guess: name (0x972c0)
};
static_assert(offsetof(CDAC_DB_Control_BattlePass_RewardLine, m_vecGroups) == 0x38, "CDAC_DB_Control_BattlePass_RewardLine::m_vecGroups");
static_assert(offsetof(CDAC_DB_Control_BattlePass_RewardLine, m_mapItemToGroup) == 0xa8, "CDAC_DB_Control_BattlePass_RewardLine::m_mapItemToGroup");
static_assert(offsetof(CDAC_DB_Control_BattlePass_RewardLine, m_nEventID) == 0x158, "CDAC_DB_Control_BattlePass_RewardLine::m_nEventID");
static_assert(offsetof(CDAC_DB_Control_BattlePass_RewardLine, m_nSelectedGroup) == 0x15c, "CDAC_DB_Control_BattlePass_RewardLine::m_nSelectedGroup");
static_assert(offsetof(CDAC_DB_Control_BattlePass_RewardLine, m_nStartXp) == 0x198, "CDAC_DB_Control_BattlePass_RewardLine::m_nStartXp");
static_assert(offsetof(CDAC_DB_Control_BattlePass_RewardLine, m_bHasItemInspector) == 0x1ad, "CDAC_DB_Control_BattlePass_RewardLine::m_bHasItemInspector");
static_assert(offsetof(CDAC_DB_Control_BattlePass_RewardLine, m_hProgressPanel) == 0x1d8, "CDAC_DB_Control_BattlePass_RewardLine::m_hProgressPanel");
static_assert(sizeof(CDAC_DB_Control_BattlePass_RewardLine) == 0x1e8, "CDAC_DB_Control_BattlePass_RewardLine size");
