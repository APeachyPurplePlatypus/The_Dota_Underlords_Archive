// The jobs that claim an event reward: the bodies of the job lambdas (slot 7 of GCSDK::GCClientJobLambda) and the functions that
// start them. The starting functions cannot be recorded, the RTTI name of a lambda holds a hash of the original source.
// src: the job names "CDAC_UI_AchievementPanel::ClaimAchievement", "CDAC_DB_Page_Challenge_World_Map::ClaimItem", ...
// Recipe: linked /GL with --protobuf-obj dac_gcmessages_client@CMsgClientToGCEventClaimResponse
#define SOURCE2_NO_GLOBAL_DELETE
#define PANORAMA_GAME_INLINE_NEW
#include "source2/tier0_memalloc.h"
#include "dac_gcmessages_client.pb.h"

#include "source2/client_account_sync_storage.h"
#include "source2/client_reward_popup_queue.h"
#include "source2/client_ui_achievement_panel.h"
#include "source2/client_ui_global_dispatch_ops.h"
#include "source2/client_ui_popup.h"
#include "source2/client_ui_popup_manager.h"
#include "source2/gcsdk_job_lambda.h"
#include "source2/interfaces/isoundopsystem.h"
#include "source2/panorama/iuisoundsystem.h"

extern "C" __declspec(dllimport) void Msg(const char* pMsg, ...);

extern CUI_PopupManager* GetActivePopupManager_1c34e0(); // src: client.dll:0x1c34e0

// src: RTTI .?AVCDAC_UI_Popup_Battlepass_Progress@@ (constructor client.dll:0x1ad8e0)
class CDAC_UI_Popup_Battlepass_Progress : public CUI_Popup {
public:
    CDAC_UI_Popup_Battlepass_Progress(panorama::CPanel2D* pParent, const char* pszID);          // src: client.dll:0x1ad8e0
    virtual ~CDAC_UI_Popup_Battlepass_Progress();
    bool SetClaim(EventClaimID_t nClaimID, const CMsgClientToGCEventClaimResponse& response); // src: client.dll:0x1add70; guess: name

    uint8_t m_Opaque58[0xc8]; // +0x058..+0x120 // RULE-EXCEPTION: filler-member, fields that this file does not use
};
static_assert(sizeof(CDAC_UI_Popup_Battlepass_Progress) == 0x120, "CDAC_UI_Popup_Battlepass_Progress size");

// src: RTTI .?AVCDAC_UI_Popup_CityCrawl_Zone_Reward@@
class CDAC_UI_Popup_CityCrawl_Zone_Reward : public CUI_Popup {
public:
    virtual ~CDAC_UI_Popup_CityCrawl_Zone_Reward();
    virtual bool ClaimReward(); // slot 80, src: client.dll:0x1b3a20; guess: name
    EventClaimID_t m_nClaimID;  // +0x58
};

// src: RTTI .?AVCDAC_UI_Popup_CityCrawl_Prestige@@
class CDAC_UI_Popup_CityCrawl_Prestige : public CUI_Popup {
public:
    virtual ~CDAC_UI_Popup_CityCrawl_Prestige();
    bool OnDoPrestige(); // src: client.dll:0x1b3550 event "DACPopupCityCrawlDoPrestige"
    int m_nPrestige;           // +0x58 guess: name (1: the voice line of the first one)
    EventClaimID_t m_nClaimID; // +0x5c
};

const uint16_t k_unClaimTutorialBanner = 12661; // src: client.dll:0x1ca896; guess: name

bool OnChallengeMapClaimChallenge(uint16_t unClaimID); // src: client.dll:0xb1b20 event "DACChallengeMapClaimChallenge"; guess: name

template <class Callback>
static inline void StartClaimJob(const char* pszName, Callback callback) { // guess: name
    GCSDK::StartJob(new GCSDK::GCClientJobLambda<Callback>(GCSDK::GetGCClient(), pszName, callback), nullptr);
}

// client.dll:0xa0050, the lambda is client.dll:0xbbe30
bool CDAC_UI_AchievementPanel::ClaimAchievement() {
    StartClaimJob("CDAC_UI_AchievementPanel::ClaimAchievement", [this] {
        CMsgClientToGCEventClaimResponse response;
        bool bClaimed = ClientUILobbyService()->ClaimEventReward(m_nClaimID, &response);
        if (panorama::UIEngine() && bClaimed)
            Update();
    });
    return true;
}

// client.dll:0xb1b20, the lambda is client.dll:0xb1bb0, its job client.dll:0xbbc80
bool OnChallengeMapClaimChallenge(uint16_t unClaimID) {
    StartClaimJob("CDAC_DB_Page_Challenge_World_Map::ClaimItem", [unClaimID] {
        EventClaimID_t nClaimID(unClaimID);
        CMsgClientToGCEventClaimResponse response;
        if (ClientUILobbyService()->ClaimEventReward(nClaimID, &response)) {
            Msg("Success on claim claim\n");
            CDAC_UI_Popup_Battlepass_Progress* pPopup =
                new CDAC_UI_Popup_Battlepass_Progress(GetActivePopupManager_1c34e0(), "BattlepassCityprogress");
            bool bShow = pPopup->SetClaim(unClaimID, response);
            if (pPopup) {
                if (!bShow)
                    delete pPopup;
                else
                    RewardPopupQueue().QueuePopup(pPopup, 0);
            }
        } else {
            Msg("Not success on claim claim\n");
        }
    });
    return true;
}

// client.dll:0x1b3550, the lambda is client.dll:0x1b6850
bool CDAC_UI_Popup_CityCrawl_Prestige::OnDoPrestige() {
    EventClaimID_t nClaimID = m_nClaimID;
    int nPrestige = m_nPrestige;
    uint32_t nGuid = 0;
    if (g_pSoundOpSystem)
        g_pSoundOpSystem->StartSoundEvent(&nGuid, "UL_MusicStinger.CityCrawl_DoPrestige");
    StartClaimJob("CDAC_DB_Page_Challenge_World_Map::OnCityCrawlPrestige", [nClaimID, nPrestige] {
        CMsgClientToGCEventClaimResponse response;
        if (ClientUILobbyService()->ClaimEventReward(nClaimID, &response)) {
            Msg("Success on prestige\n");
            if (nPrestige == 1)
                panorama::UIEngine()->UISoundSystem()->PlaySound("UL_UI.CityCrawl_Prestige_VO_1", 2, 1.0f, 0.5f, 1.0f);
        } else {
            Msg("Not success on prestige\n");
        }
    });
    return true;
}

// client.dll:0x1b3a20, the lambda is client.dll:0x1b6740
bool CDAC_UI_Popup_CityCrawl_Zone_Reward::ClaimReward() {
    EventClaimID_t nClaimID = m_nClaimID;
    StartClaimJob("CDAC_DB_Page_Challenge_World_Map::ClaimItem", [nClaimID] {
        CMsgClientToGCEventClaimResponse response;
        if (ClientUILobbyService()->ClaimEventReward(nClaimID, &response))
            Msg("Success on claim claim\n");
        else
            Msg("Not success on claim claim\n");
    });
    return true;
}

// client.dll:0x1ba810, the lambda is client.dll:0x1ca820
void CDAC_UI_AchievementPanel::ClaimTutorialBanner() {
    if (g_AccountSyncStorage.GetBit(g_unAccountSyncTutorialFlags, ACCOUNT_SYNC_TUTORIAL_CLAIMED))
        return;
    StartClaimJob("CDAC_UI_AchievementPanel::ClaimTutorialBanner", [] {
        CMsgClientToGCEventClaimResponse response;
        ClientUILobbyService()->ClaimEventReward(k_unClaimTutorialBanner, &response);
    });
    uint16_t unFlags = g_AccountSyncStorage.GetValue(g_unAccountSyncTutorialFlags);
    g_AccountSyncStorage.SetValue(g_unAccountSyncTutorialFlags, unFlags | (1 << ACCOUNT_SYNC_TUTORIAL_CLAIMED));
}
