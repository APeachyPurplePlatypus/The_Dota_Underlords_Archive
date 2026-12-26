// src: client.dll batch 24 (gem-w4 r14) - Panorama CUIEvent0/1/2 dispatchers & page/popup dtors
// Canonical game recipe: --profile valve --toolset 14.29.30148 -- /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include

#include <stdint.h>
#include <float.h>
#include "source2/panorama_event_parse.h"

namespace panorama {

class IUISoundSystem {
public:
    virtual void v00();
    virtual void PlaySoundEffect(const char* pszSound, uint8_t nType, float flParam3, float flVolume, float flPitch); // +0x08
};

} // namespace panorama

#define DAC_DECLARE_EVENT0(name)                                                                    \
    class name {                                                                                    \
    public:                                                                                         \
        static CUIEventType s_EventType;                                                            \
        static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget)                     \
        {                                                                                           \
            return new panorama::CUIEvent0(s_EventType, pTarget ? pTarget->UIPanel() : nullptr);    \
        }                                                                                           \
    }

#define DAC_DECLARE_EVENT1(name, T0)                                                                            \
    class name {                                                                                                \
    public:                                                                                                     \
        static CUIEventType s_EventType;                                                                        \
        static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, T0 a0)                          \
        {                                                                                                       \
            return new panorama::CUIEvent1<T0>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, a0);        \
        }                                                                                                       \
    }

#define DAC_DECLARE_PANEL_EVENT2(name, T0, T1)                                                                      \
    class name {                                                                                                    \
    public:                                                                                                         \
        static CUIEventType s_EventType;                                                                            \
        static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, T0 a0, T1 a1)                       \
        {                                                                                                           \
            return new panorama::CUIPanelEvent2<T0, T1>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, a0, a1);\
        }                                                                                                           \
    }

DAC_DECLARE_EVENT0(DACEvent_10a87bc);                                   // src: client.dll:0x10a87bc
DAC_DECLARE_EVENT0(DACEvent_10a95c8);                                   // src: client.dll:0x10a95c8
DAC_DECLARE_EVENT0(DACShopVisibilityEvent);                             // src: client.dll:0x10a95d0
DAC_DECLARE_EVENT0(DACEvent_10a8f88);                                   // src: client.dll:0x10a8f88
DAC_DECLARE_EVENT0(DACEvent_10ae9f4);                                   // src: client.dll:0x10ae9f4
DAC_DECLARE_EVENT1(DACPlaySoundUIEvent, const char*);                   // src: client.dll:0x10a8fb0
DAC_DECLARE_PANEL_EVENT2(DACRewardTooltipEvent, const char*, const char*); // src: client.dll:0x10c9cc8

extern void* g_pStateObj_1131b80;                       // src: client.dll:0x1131b80
extern int32_t g_nCurrentMode_115a34c;                  // src: client.dll:0x115a34c
extern int32_t g_nGamePhase_115a360;                    // src: client.dll:0x115a360
extern panorama::IUIEvent* MakeEvent_0f0130(void* pObj);// src: client.dll:0x0f0130
extern panorama::IUIEvent* MakeEvent_0f0030(void* pObj);// src: client.dll:0x0f0030
extern panorama::IUIEvent* MakeEvent_148700(void* pObj);// src: client.dll:0x148700

struct CModeHolder_0f5c70 {
    uint8_t m_Lead[0x2c];
    int32_t m_nMode; // +0x2c
};

// src: guess - dispatches mode-dependent events (client.dll:0x0f5c70, 273 B)
bool DispatchModeEvent_0f5c70(CModeHolder_0f5c70* pSelf) {
    if (pSelf->m_nMode == 2) {
        panorama::UIEngine()->DispatchEvent(MakeEvent_0f0130(g_pStateObj_1131b80));
        panorama::UIEngine()->DispatchEvent(DACEvent_10a87bc::MakeEvent(nullptr));
    } else if (pSelf->m_nMode == 1) {
        g_nCurrentMode_115a34c = 1;
        panorama::UIEngine()->DispatchEvent(MakeEvent_0f0030(g_pStateObj_1131b80));
    }
    return true;
}

class CPanoramaPanelOps24 {
public:
    virtual void v000(); virtual void v001(); virtual void v002(); virtual void v003();
    virtual void v004(); virtual void v005(); virtual void v006();
    virtual panorama::IUIPanel* GetParentLike_038();                            // +0x038 (slot 7)
    virtual void v008(); virtual void v009(); virtual void v010(); virtual void v011();
    virtual void v012();
    virtual void LoadLayout(const char* pszFile, bool bOverride, bool bPartial); // +0x068 (slot 13)
    virtual void v014(); virtual void v015(); virtual void v016(); virtual void v017();
    virtual void v018(); virtual void v019(); virtual void v020(); virtual void v021();
    virtual void v022(); virtual void v023(); virtual void v024(); virtual void v025();
    virtual void v026(); virtual void v027(); virtual void v028(); virtual void v029();
    virtual void v030(); virtual void v031(); virtual void v032(); virtual void v033();
    virtual void v034(); virtual void v035(); virtual void v036(); virtual void v037();
    virtual void v038(); virtual void v039(); virtual void v040(); virtual void v041();
    virtual void v042(); virtual void v043(); virtual void v044(); virtual void v045();
    virtual void v046(); virtual void v047(); virtual void v048(); virtual void v049();
    virtual void v050(); virtual void v051(); virtual void v052(); virtual void v053();
    virtual void v054(); virtual void v055(); virtual void v056(); virtual void v057();
    virtual void v058(); virtual void v059(); virtual void v060(); virtual void v061();
    virtual void v062(); virtual void v063(); virtual void v064(); virtual void v065();
    virtual void v066(); virtual void v067(); virtual void v068(); virtual void v069();
    virtual void v070(); virtual void v071(); virtual void v072(); virtual void v073();
    virtual void v074(); virtual void v075(); virtual void v076(); virtual void v077();
    virtual void v078(); virtual void v079(); virtual void v080(); virtual void v081();
    virtual void v082(); virtual void v083(); virtual void v084(); virtual void v085();
    virtual void v086(); virtual void v087(); virtual void v088(); virtual void v089();
    virtual void v090(); virtual void v091(); virtual void v092(); virtual void v093();
    virtual void v094(); virtual void v095(); virtual void v096(); virtual void v097();
    virtual void v098(); virtual void v099(); virtual void v100(); virtual void v101();
    virtual void v102(); virtual void v103(); virtual void v104(); virtual void v105();
    virtual void v106(); virtual void v107(); virtual void v108(); virtual void v109();
    virtual void v110(); virtual void v111(); virtual void v112(); virtual void v113();
    virtual void v114(); virtual void v115(); virtual void v116(); virtual void v117();
    virtual void v118(); virtual void v119(); virtual void v120(); virtual void v121();
    virtual void v122(); virtual void v123(); virtual void v124(); virtual void v125();
    virtual void v126(); virtual void v127(); virtual void v128(); virtual void v129();
    virtual void v130(); virtual void v131(); virtual void v132(); virtual void v133();
    virtual void v134(); virtual void v135(); virtual void v136(); virtual void v137();
    virtual void v138(); virtual void v139();
    virtual void AddClass(const char* pszClass);                                // +0x460 (slot 140)
    virtual void v141(); virtual void v142(); virtual void v143(); virtual void v144();
    virtual void v145(); virtual void v146(); virtual void v147(); virtual void v148();
    virtual void v149(); virtual void v150(); virtual void v151(); virtual void v152();
    virtual void v153(); virtual void v154(); virtual void v155();
    virtual void SetHasClass(const char* pszClass, bool bHasClass);             // +0x4e0 (slot 156)
    virtual void v157(); virtual void v158(); virtual void v159();
    virtual void v160(); virtual void v161(); virtual void v162(); virtual void v163();
    virtual void v164(); virtual void v165();
    virtual void SetVisible(bool bVisible);                                     // +0x530 (slot 166)
    virtual void v167(); virtual void v168(); virtual void v169(); virtual void v170();
    virtual void v171(); virtual void v172(); virtual void v173(); virtual void v174();
    virtual void v175(); virtual void v176(); virtual void v177(); virtual void v178();
    virtual void v179(); virtual void v180(); virtual void v181(); virtual void v182();
    virtual void v183(); virtual void v184(); virtual void v185(); virtual void v186();
    virtual void v187(); virtual void v188(); virtual void v189(); virtual void v190();
    virtual void v191(); virtual void v192(); virtual void v193(); virtual void v194();
    virtual void v195(); virtual void v196(); virtual void v197(); virtual void v198();
    virtual void v199(); virtual void v200(); virtual void v201(); virtual void v202();
    virtual void v203(); virtual void v204(); virtual void v205(); virtual void v206();
    virtual void v207(); virtual void v208(); virtual void v209(); virtual void v210();
    virtual void v211(); virtual void v212(); virtual void v213(); virtual void v214();
    virtual void v215(); virtual void v216(); virtual void v217(); virtual void v218();
    virtual void v219(); virtual void v220(); virtual void v221(); virtual void v222();
    virtual void v223(); virtual void v224(); virtual void v225(); virtual void v226();
    virtual void v227(); virtual void v228(); virtual void v229(); virtual void v230();
    virtual void v231(); virtual void v232();
    virtual void SetTransitionDuration(float flDuration);                       // +0x748 (slot 233)
};

struct CPanelHolder24 {
    void* m_pVtbl;
    CPanoramaPanelOps24* m_pPanel; // +0x08
};

// src: str "Visible" (client.dll:0x228860, 292 B)
bool HideShopAndDispatch(CPanelHolder24* pSelf) {
    pSelf->m_pPanel->SetHasClass("Visible", false);
    if (g_nGamePhase_115a360 != 8)
        panorama::UIEngine()->DispatchEvent(DACEvent_10a95c8::MakeEvent(nullptr));
    panorama::UIEngine()->DispatchEvent(DACShopVisibilityEvent::MakeEvent(nullptr));
    return true;
}

struct CRewardTooltipHolder {
    void* m_pVtbl;
    panorama::IUIPanelClient* m_pPanel; // +0x08
    const char* m_pszTitle;             // +0x10
};

// src: str "#DAC_Reward_Tooltip_Body" (client.dll:0x191740, 326 B)
void ShowRewardTooltip(CRewardTooltipHolder* pSelf) {
    panorama::UIEngine()->UISoundSystem()->PlaySoundEffect("UL_UI.Loadout_Panel_Rollover", 2, 1.0f, 0.5f, 1.0f);
    panorama::UIEngine()->DispatchEvent(
        DACRewardTooltipEvent::MakeEvent(pSelf->m_pPanel, pSelf->m_pszTitle, "#DAC_Reward_Tooltip_Body"));
}

// src: str "ShowVictory" (client.dll:0x1ccaa0, 202 B)
bool OnShowVictory(CPanelHolder24* pSelf) {
    pSelf->m_pPanel->AddClass("ShowVictory");
    panorama::UIEngine()->DispatchEvent(MakeEvent_148700(g_pStateObj_1131b80));
    panorama::UIEngine()->DispatchEventAsync(0.1f, DACEvent_10a8f88::MakeEvent(nullptr));
    return true;
}

extern void ShopPrep_227fb0(void* pSelf); // src: client.dll:0x227fb0
extern uint8_t g_ShopState_1158aa0;       // src: client.dll:0x1158aa0
extern void NotifyShopState_64f1a0(uint8_t* pState, int32_t nMode, bool bFlag); // src: client.dll:0x64f1a0

// src: str "Shop.Available" (client.dll:0x228760, 249 B)
bool ShowShopAndDispatch(CPanelHolder24* pSelf) {
    ShopPrep_227fb0(pSelf);
    panorama::UIEngine()->UISoundSystem()->PlaySoundEffect("Shop.Available", 2, 1.0f, 0.5f, 1.0f);
    pSelf->m_pPanel->SetHasClass("Visible", true);
    panorama::UIEngine()->DispatchEvent(DACShopVisibilityEvent::MakeEvent(nullptr));
    NotifyShopState_64f1a0(&g_ShopState_1158aa0, 3, true);
    return true;
}

extern uint8_t* GetCurrencyMgr_918b80();                          // src: client.dll:0x918b80
extern void CopyCurrencyPrices_9352f0(void* pDst, const void* pMsg); // src: client.dll:0x9352f0
extern uint8_t* GetStoreUI_0e5780();                              // src: client.dll:0x0e5780
extern void RefreshStore_0e5d60(void* pObj);                      // src: client.dll:0x0e5d60

// src: cls CInlineJob_CMsgGCToClientCurrencyPricePoints (client.dll:0x649ce0, 172 B)
void CInlineJob_CMsgGCToClientCurrencyPricePoints_Run(void* pSelf, void* pUnused, const void* pMsg) {
    CopyCurrencyPrices_9352f0(GetCurrencyMgr_918b80() + 0x550, pMsg);
    RefreshStore_0e5d60(GetStoreUI_0e5780() + 0x98);
    panorama::UIEngine()->DispatchEventAsync(0.0f, DACEvent_10ae9f4::MakeEvent(nullptr));
}

// src: RTTI .?AVCUI_Page@@ (client.dll:0xaf5d30 ctor, 0xaf5df0 dtor)
class CUI_Page {
public:
    CPanoramaPanelOps24* m_pPanel; // +0x08
    uint8_t m_PageBase[0x10];
    CUI_Page(panorama::IUIPanel* pParent, const char* pszID); // src: client.dll:0xaf5d30
    virtual ~CUI_Page();                                      // src: client.dll:0xaf5df0
};

// src: RTTI .?AVCDAC_DB_Page@@
class CDAC_DB_Page : public CUI_Page {
public:
    uint32_t m_nField20; // +0x20
    uint32_t m_nPad24;
    CDAC_DB_Page(panorama::IUIPanel* pParent, const char* pszID) : CUI_Page(pParent, pszID) {
        m_nField20 = 0;
        m_pPanel->SetTransitionDuration(FLT_MAX);
        m_pPanel->SetVisible(true);
    }
};

// src: RTTI .?AVCDAC_DB_Page_Heropedia_HowToPlay@@
class CDAC_DB_Page_Heropedia_HowToPlay : public CDAC_DB_Page {
public:
    bool m_bField28; // +0x28
    CDAC_DB_Page_Heropedia_HowToPlay(const char* pszID, CPanoramaPanelOps24* pParent); // src: client.dll:0x0b7f10
    virtual ~CDAC_DB_Page_Heropedia_HowToPlay() override;                              // src: client.dll:0x0b80b0
};

// src: RTTI .?AVCDAC_DB_Page_Heropedia_HowToPlay@@ (client.dll:0x0b7f10, 403 B)
CDAC_DB_Page_Heropedia_HowToPlay::CDAC_DB_Page_Heropedia_HowToPlay(const char* pszID, CPanoramaPanelOps24* pParent)
    : CDAC_DB_Page(pParent ? pParent->GetParentLike_038() : nullptr, pszID) {
    m_pPanel->SetTransitionDuration(FLT_MAX);
    m_pPanel->SetVisible(true);
    m_bField28 = false;
    m_pPanel->LoadLayout("file://{resources}/layout/dac_db_page_heropedia_how_to_play.xml", false, false);
    panorama::UIEngine()->DispatchEventAsync(0.0f, DACPlaySoundUIEvent::MakeEvent(nullptr, "DAC_UI.SeasonInfo_ItemsOpen"));
}

// src: RTTI .?AVCDAC_DB_Page_Heropedia_HowToPlay@@ (client.dll:0x0b80b0, 242 B)
CDAC_DB_Page_Heropedia_HowToPlay::~CDAC_DB_Page_Heropedia_HowToPlay() {
    panorama::UIEngine()->DispatchEventAsync(0.0f, DACPlaySoundUIEvent::MakeEvent(nullptr, "DAC_UI.SeasonInfo_ItemsExit"));
}

// src: RTTI .?AVCDAC_DB_Page_Heropedia_Items@@
class CDAC_DB_Page_Heropedia_Items : public CDAC_DB_Page {
public:
    uint8_t m_Extra[0x28]; // sizeof == 0x50
    virtual ~CDAC_DB_Page_Heropedia_Items() override; // src: client.dll:0x0b84d0
};

// src: RTTI .?AVCDAC_DB_Page_Heropedia_Items@@ (client.dll:0x0b84d0, 242 B)
CDAC_DB_Page_Heropedia_Items::~CDAC_DB_Page_Heropedia_Items() {
    panorama::UIEngine()->DispatchEventAsync(0.0f, DACPlaySoundUIEvent::MakeEvent(nullptr, "DAC_UI.SeasonInfo_ItemsExit"));
}

// Factory wrapper for 0x0b7f10
CDAC_DB_Page_Heropedia_HowToPlay* CreateHowToPlayPage(const char* pszID, CPanoramaPanelOps24* pParent) {
    return new CDAC_DB_Page_Heropedia_HowToPlay(pszID, pParent);
}

class CDAC_UI_Popup_Base {
public:
    virtual ~CDAC_UI_Popup_Base(); // src: client.dll:0x93f330
};

// src: RTTI .?AVCDAC_UI_Popup_Heropedia_Synergy@@
class CDAC_UI_Popup_Heropedia_Synergy : public CDAC_UI_Popup_Base {
public:
    uint8_t m_Fields[0x68]; // sizeof == 0x70
    virtual ~CDAC_UI_Popup_Heropedia_Synergy() override; // src: client.dll:0x1bfdf0
};

// src: RTTI .?AVCDAC_UI_Popup_Heropedia_Synergy@@ (client.dll:0x1bfdf0, 232 B)
CDAC_UI_Popup_Heropedia_Synergy::~CDAC_UI_Popup_Heropedia_Synergy() {
    panorama::UIEngine()->DispatchEventAsync(0.0f, DACPlaySoundUIEvent::MakeEvent(nullptr, "DAC_UI.SeasonInfo_AllianceClose"));
}
