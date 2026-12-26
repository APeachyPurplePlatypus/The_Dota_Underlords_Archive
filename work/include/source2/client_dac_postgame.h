#pragma once
// src: RTTI (.?AVCDAC_DB_Page_PostGame@@, .?AVCDAC_DB_Page@@, .?AVCUI_Page@@,
//            .?AVCPanel2D@panorama@@ in client.dll)
//      str "SpinIn" @ 0xd19728, "UL_UI.PostGame_PaperSpin" @ 0xd19748
// Canonical Source 2 CDAC_DB_Page_PostGame header
// (reads panorama_panel2d.h & tier0_memalloc.h read-only).

#include <stddef.h>
#include <stdint.h>

#include "panorama_panel2d.h"
#include "client_ui_page.h"
#include "tier0_memalloc.h"

class CDAC_UI_UnderlordScenePanel;
class CDAC_UI_Scoreboard;

struct CDacPostGameUtlMemory {
    void* m_pMemory;            // +0x00
    int32_t m_nAllocationCount; // +0x08
    int32_t m_nGrowSize;        // +0x0c

    ~CDacPostGameUtlMemory() { Purge(); }

    void Purge() {
        if ((m_nGrowSize & static_cast<int32_t>(0xC0000000u)) == 0) {
            if (m_pMemory) {
                g_pMemAlloc->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }
};

struct CDacPostGameUtlVector {
    int32_t m_Size;                 // +0x00
    CDacPostGameUtlMemory m_Memory; // +0x08

    ~CDacPostGameUtlVector() {
        m_Size = 0;
        m_Memory.Purge();
    }
};
static_assert(sizeof(CDacPostGameUtlVector) == 0x18, "CDacPostGameUtlVector size");

struct CDacPostGameSub28 {
    uint8_t m_Opaque00[0x80]; // +0x00..+0x80 // RULE-EXCEPTION: filler-member, the protobuf message CMsgIndividualPostMatchStats (0x6cc7a0 takes it as such; sizeof 0x80), kept opaque so that this header does not need the generated one

    ~CDacPostGameSub28(); // src: client.dll:0x38e930
};
static_assert(sizeof(CDacPostGameSub28) == 0x80, "CDacPostGameSub28 size");

class IDacPostGameSoundMgr {
public:
    virtual void v00();
    virtual void PlaySound(const char* pszSound, uint8_t nMode, float flVol, float flPitch, float flParam5); // slot 1 (+0x08)
};

class IDacPostGameUIEngine {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20();
    virtual IDacPostGameSoundMgr* GetSoundManager(); // slot 21 (+0xa8)
    virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26();
    virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36();
    virtual void v37(); virtual void v38(); virtual void v39(); virtual void v40(); virtual void v41();
    virtual void v42(); virtual void v43(); virtual void v44(); virtual void v45(); virtual void v46();
    virtual void v47(); virtual void v48(); virtual void v49(); virtual void v50();
    virtual void DispatchEventAsync(float flDelay, panorama::IUIEvent* pEvent); // slot 51 (+0x198)
};

class IDacPostGamePanelOps {
public:
    virtual void v000(); virtual void v001(); virtual void v002(); virtual void v003(); virtual void v004();
    virtual void v005(); virtual void v006(); virtual void v007(); virtual void v008(); virtual void v009();
    virtual void v010(); virtual void v011(); virtual void v012(); virtual void v013(); virtual void v014();
    virtual void v015(); virtual void v016(); virtual void v017(); virtual void v018(); virtual void v019();
    virtual void v020(); virtual void v021(); virtual void v022(); virtual void v023(); virtual void v024();
    virtual void v025(); virtual void v026(); virtual void v027(); virtual void v028(); virtual void v029();
    virtual void v030(); virtual void v031(); virtual void v032(); virtual void v033(); virtual void v034();
    virtual void v035(); virtual void v036(); virtual void v037(); virtual void v038(); virtual void v039();
    virtual void v040(); virtual void v041(); virtual void v042(); virtual void v043(); virtual void v044();
    virtual void v045(); virtual void v046(); virtual void v047(); virtual void v048(); virtual void v049();
    virtual void v050(); virtual void v051(); virtual void v052(); virtual void v053(); virtual void v054();
    virtual void v055(); virtual void v056(); virtual void v057(); virtual void v058(); virtual void v059();
    virtual void v060(); virtual void v061(); virtual void v062(); virtual void v063(); virtual void v064();
    virtual void v065(); virtual void v066(); virtual void v067(); virtual void v068(); virtual void v069();
    virtual void v070(); virtual void v071(); virtual void v072(); virtual void v073(); virtual void v074();
    virtual void v075(); virtual void v076(); virtual void v077(); virtual void v078(); virtual void v079();
    virtual void v080(); virtual void v081(); virtual void v082(); virtual void v083(); virtual void v084();
    virtual void v085(); virtual void v086(); virtual void v087(); virtual void v088(); virtual void v089();
    virtual void v090(); virtual void v091(); virtual void v092(); virtual void v093(); virtual void v094();
    virtual void v095(); virtual void v096(); virtual void v097(); virtual void v098(); virtual void v099();
    virtual void v100(); virtual void v101(); virtual void v102(); virtual void v103(); virtual void v104();
    virtual void v105(); virtual void v106(); virtual void v107(); virtual void v108(); virtual void v109();
    virtual void v110(); virtual void v111(); virtual void v112(); virtual void v113(); virtual void v114();
    virtual void v115(); virtual void v116(); virtual void v117(); virtual void v118(); virtual void v119();
    virtual void v120(); virtual void v121(); virtual void v122(); virtual void v123(); virtual void v124();
    virtual void v125(); virtual void v126(); virtual void v127(); virtual void v128(); virtual void v129();
    virtual void v130(); virtual void v131(); virtual void v132(); virtual void v133(); virtual void v134();
    virtual void v135(); virtual void v136(); virtual void v137(); virtual void v138(); virtual void v139();
    virtual void v140(); virtual void v141(); virtual void v142(); virtual void v143(); virtual void v144();
    virtual void AddClassAfterDelay(const char* pszClass, float flDelay); // slot 145 (+0x488)
};

struct CDacPostGameConVar {
    uint8_t m_Opaque00[0x54]; // +0x00..+0x54 // RULE-EXCEPTION: filler-member, opaque ConVar prefix before m_flValue (+0x54)
    float m_flValue;          // +0x54
};
static_assert(offsetof(CDacPostGameConVar, m_flValue) == 0x54, "CDacPostGameConVar::m_flValue");

extern IDacPostGameUIEngine* g_pDacPostGameUIEngine; // src: client.dll:0x1121670
extern CDacPostGameConVar* g_pDacPostGameDelayCVar;  // src: client.dll:0x1146e18

// CUI_Page / CDAC_DB_Page: see client_ui_page.h (p4 2026-11-28).

class CDAC_DB_Page_PostGame : public CDAC_DB_Page {
public:
    CDAC_DB_Page_PostGame(panorama::CPanel2D* pParent, const char* pchPanelID); // src: client.dll:0xd7da0
    CDacPostGameSub28 m_MatchRecord;   // +0x28..+0xa8
    uint8_t m_OpaqueA8[0x4c];          // +0xa8..+0xf4 // RULE-EXCEPTION: filler-member, opaque postgame page fields (zeroed by the constructor)
    bool m_bScoreboardShown;           // +0xf4 guess: name (set when the page goes to "ScoreboardPage" or leaves it)
    uint8_t m_OpaqueF5[0xb];           // +0xf5..+0x100 // RULE-EXCEPTION: filler-member, opaque postgame page fields
    CDAC_UI_Scoreboard* m_pScoreboard; // +0x100 (0xd90a0 gives it the match statistics)
    void* m_pUnk108;                   // +0x108 null in the constructor
    CDacPostGameUtlVector m_vecItems;  // +0x110..+0x128
    uint8_t m_Opaque128[0x28];         // +0x128..+0x150 // RULE-EXCEPTION: filler-member, opaque postgame page fields before m_pUnderlordPanel (+0x150)
    CDAC_UI_UnderlordScenePanel* m_pUnderlordPanel; // +0x150 passed to CDAC_Speech::SetCurrentPanel (0xda113)

    bool OnClientConnectionStateChanged(); // src: client.dll:0xd91f0 event "DACClientConnectionStateChanged"
    bool OnShowScoreboard();               // src: client.dll:0xd90a0; guess: name (switches the class "Page" to "ScoreboardPage")
    bool OnRewardXpAnimationComplete();    // src: client.dll:0xdb790 event "DACBattlepassRewardXpAnimationComplete"
    bool OnReturnToGame();                 // src: client.dll:0xdbe50
    panorama::IUIEvent* CreateNextStepEvent(); // src: client.dll:0x0d7020

    ~CDAC_DB_Page_PostGame() override;
    void OnShow();
};
static_assert(offsetof(CDAC_DB_Page_PostGame, m_MatchRecord) == 0x28, "CDAC_DB_Page_PostGame::m_MatchRecord");
static_assert(offsetof(CDAC_DB_Page_PostGame, m_bScoreboardShown) == 0xf4, "CDAC_DB_Page_PostGame::m_bScoreboardShown");
static_assert(offsetof(CDAC_DB_Page_PostGame, m_pScoreboard) == 0x100, "CDAC_DB_Page_PostGame::m_pScoreboard");
static_assert(offsetof(CDAC_DB_Page_PostGame, m_vecItems) == 0x110, "CDAC_DB_Page_PostGame::m_vecItems");
static_assert(offsetof(CDAC_DB_Page_PostGame, m_pUnderlordPanel) == 0x150, "CDAC_DB_Page_PostGame::m_pUnderlordPanel");
static_assert(sizeof(CDAC_DB_Page_PostGame) == 0x158, "CDAC_DB_Page_PostGame size");
