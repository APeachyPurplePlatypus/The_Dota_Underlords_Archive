// src: client.dll batch 20 (gem-w4 r12) - Panorama CUIEvent0 / CUIEvent3 dispatchers
// Canonical game recipe: --profile valve --toolset 14.29.30148 -- /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include

#include <stdint.h>
#include "source2/panorama_event_parse.h"

#define DAC_DECLARE_EVENT0(name)                                                                    \
    class name {                                                                                    \
    public:                                                                                         \
        static CUIEventType s_EventType;                                                            \
        static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget)                     \
        {                                                                                           \
            return new panorama::CUIEvent0(s_EventType, pTarget ? pTarget->UIPanel() : nullptr);    \
        }                                                                                           \
    }

DAC_DECLARE_EVENT0(DACInvisibleModeChanged);          // src: client.dll:0x10a8eac
DAC_DECLARE_EVENT0(DACPopupRankUpReady);              // src: client.dll:0x10a87ec
DAC_DECLARE_EVENT0(DACPlayerChallengeComplete);       // src: client.dll:0x10a9178
DAC_DECLARE_EVENT0(DACScoreboardStateChanged);        // src: client.dll:0x10a8cb4
DAC_DECLARE_EVENT0(DACPopupResetOrGrantRefresh);      // src: client.dll:0x10a90d8

// src: str "dac_invisible_mode" (client.dll:0x178b70, 137 B)
void OnDACInvisibleModeChanged() {
    panorama::UIEngine()->DispatchEventAsync(0.2f, DACInvisibleModeChanged::MakeEvent(nullptr));
}

// src: cls CDAC_UI_Popup_RankUp (client.dll:0x1cdc00, 137 B)
void CDAC_UI_Popup_RankUp_Dispatch05() {
    panorama::UIEngine()->DispatchEventAsync(0.5f, DACPopupRankUpReady::MakeEvent(nullptr));
}

// src: cls CGameMsg_k_EMsgPlayerChallengeCompletePrediction (client.dll:0x67a000, 137 B)
void CGameMsg_k_EMsgPlayerChallengeCompletePrediction_Dispatch() {
    panorama::UIEngine()->DispatchEventAsync(1.0f, DACPlayerChallengeComplete::MakeEvent(nullptr));
}

class PlayerSlot_t {
public:
    PlayerSlot_t() : m_nSlot(0) {}
    uint8_t m_nSlot;
};

#define DAC_DECLARE_EVENT3(name, T0, T1, T2)                                                                        \
    class name {                                                                                                    \
    public:                                                                                                         \
        static CUIEventType s_EventType;                                                                            \
        static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, T0 a0, T1 a1, T2 a2)                \
        {                                                                                                           \
            return new panorama::CUIEvent3<T0, T1, T2>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, a0, a1, a2); \
        }                                                                                                           \
    }

DAC_DECLARE_EVENT3(DACPlayerWinStreak, uint32_t, PlayerSlot_t, uint32_t);       // src: client.dll:0x10a8c84
DAC_DECLARE_EVENT3(DACPlayerLevelUp, uint32_t, PlayerSlot_t, uint32_t);         // src: client.dll:0x10a8c88
DAC_DECLARE_EVENT3(DACPlayerAcquiredItem, uint32_t, PlayerSlot_t, uint32_t);    // src: client.dll:0x10a8c90

struct CDACGameMsgPlayerEventPayload {
    void* m_pVtbl;             // +0x00
    uint64_t m_nInternalMeta;  // +0x08
    uint64_t m_nCachedSize;    // +0x10
    PlayerSlot_t m_PlayerSlot; // +0x18
    uint32_t m_nArg2;          // +0x1c
    uint32_t m_nArg0;          // +0x20
};

#define DEFINE_PLAYER_MSG_DISPATCH(Name, EvCls)                                                    \
    void Name(void* pSelf, const CDACGameMsgPlayerEventPayload* pMsg) {                            \
        panorama::UIEngine()->DispatchEventAsync(                                                  \
            0.0f, EvCls::MakeEvent(nullptr, pMsg->m_nArg0, pMsg->m_PlayerSlot, pMsg->m_nArg2));    \
    }

// src: cls CGameMsg_k_EMsgPlayerWinStreak (client.dll:0x6c11a0, 183 B)
DEFINE_PLAYER_MSG_DISPATCH(CGameMsg_k_EMsgPlayerWinStreak_Dispatch, DACPlayerWinStreak)
// src: cls CGameMsg_k_EMsgPlayerLevelUp (client.dll:0x6c12c0, 183 B)
DEFINE_PLAYER_MSG_DISPATCH(CGameMsg_k_EMsgPlayerLevelUp_Dispatch, DACPlayerLevelUp)
// src: cls CGameMsg_k_EMsgPlayerAcquiredItem (client.dll:0x6c1510, 183 B)
DEFINE_PLAYER_MSG_DISPATCH(CGameMsg_k_EMsgPlayerAcquiredItem_Dispatch, DACPlayerAcquiredItem)

class IEventGameClient {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void FireNamedEvent(const char* pszName); // +0x120 (slot 36)
};
extern IEventGameClient* g_pEventGameClient;                    // src: client.dll:0x118e828
extern void ClosePopupPanel(void* pPopup, bool bImmediate);     // src: client.dll:0x93f5d0

// src: str "event_reset_everything" (client.dll:0x1b1ec0, 179 B)
bool OnPopupResetEverything(void* pPopup) {
    g_pEventGameClient->FireNamedEvent("event_reset_everything");
    panorama::UIEngine()->DispatchEvent(DACPopupResetOrGrantRefresh::MakeEvent(nullptr));
    ClosePopupPanel(pPopup, false);
    return true;
}

// src: str "event_grant_ownership" (client.dll:0x1b1f80, 179 B)
bool OnPopupGrantOwnership(void* pPopup) {
    g_pEventGameClient->FireNamedEvent("event_grant_ownership");
    panorama::UIEngine()->DispatchEvent(DACPopupResetOrGrantRefresh::MakeEvent(nullptr));
    ClosePopupPanel(pPopup, false);
    return true;
}

class CPanelWithAttr {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(); virtual void v49(); virtual void v50(); virtual void v51();
    virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55();
    virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59();
    virtual void v60(); virtual void v61(); virtual void v62(); virtual void v63();
    virtual void v64(); virtual void v65(); virtual void v66(); virtual void v67();
    virtual void v68(); virtual void v69(); virtual void v70(); virtual void v71();
    virtual void v72(); virtual void v73(); virtual void v74(); virtual void v75();
    virtual void v76(); virtual void v77(); virtual void v78(); virtual void v79();
    virtual void v80(); virtual void v81(); virtual void v82(); virtual void v83();
    virtual void v84(); virtual void v85(); virtual void v86(); virtual void v87();
    virtual void v88(); virtual void v89(); virtual void v90(); virtual void v91();
    virtual void v92(); virtual void v93(); virtual void v94(); virtual void v95();
    virtual void v96(); virtual void v97(); virtual void v98(); virtual void v99();
    virtual void v100(); virtual void v101(); virtual void v102(); virtual void v103();
    virtual void v104(); virtual void v105(); virtual void v106(); virtual void v107();
    virtual void v108(); virtual void v109(); virtual void v110(); virtual void v111();
    virtual void v112(); virtual void v113(); virtual void v114(); virtual void v115();
    virtual void v116(); virtual void v117(); virtual void v118(); virtual void v119();
    virtual void v120(); virtual void v121(); virtual void v122(); virtual void v123();
    virtual void v124(); virtual void v125(); virtual void v126(); virtual void v127();
    virtual void v128(); virtual void v129(); virtual void v130(); virtual void v131();
    virtual void v132(); virtual void v133(); virtual void v134(); virtual void v135();
    virtual void v136(); virtual void v137(); virtual void v138(); virtual void v139();
    virtual void v140(); virtual void v141(); virtual void v142(); virtual void v143();
    virtual void v144(); virtual void v145(); virtual void v146(); virtual void v147();
    virtual void v148(); virtual void v149(); virtual void v150(); virtual void v151();
    virtual void v152(); virtual void v153(); virtual void v154(); virtual void v155();
    virtual void v156(); virtual void v157(); virtual void v158(); virtual void v159();
    virtual void SetAttributeString(const char* pszKey, const char* pszVal); // +0x500 (slot 160)
};
struct CScoreboardPanelHolder {
    void* m_pVtbl;
    CPanelWithAttr* m_pPanel; // +0x08
};

// src: str "ScoreboardVisible" (client.dll:0x157170, 161 B)
bool OnScoreboardVisible(CScoreboardPanelHolder* pHolder) {
    pHolder->m_pPanel->SetAttributeString("ScoreboardState", "ScoreboardVisible");
    panorama::UIEngine()->DispatchEventAsync(0.0f, DACScoreboardStateChanged::MakeEvent(nullptr));
    return true;
}

// src: str "ScoreboardHidden" (client.dll:0x157310, 161 B)
bool OnScoreboardHidden(CScoreboardPanelHolder* pHolder) {
    pHolder->m_pPanel->SetAttributeString("ScoreboardState", "ScoreboardHidden");
    panorama::UIEngine()->DispatchEventAsync(0.0f, DACScoreboardStateChanged::MakeEvent(nullptr));
    return true;
}
