// src: client.dll batch 23 (gem-w4 r14) - Panorama CUIEvent0/1 / CUIPanelEvent0 dispatchers
// Canonical game recipe: --profile valve --toolset 14.29.30148 -- /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include

#include <stdint.h>
#include "source2/panorama_event_parse.h"

class EventChallengeSlotID_t {
public:
    EventChallengeSlotID_t() : m_nValue(0) {}
    explicit EventChallengeSlotID_t(uint16_t nVal) : m_nValue(nVal) {}
    uint16_t m_nValue;
};

#define DAC_DECLARE_EVENT0(name)                                                                    \
    class name {                                                                                    \
    public:                                                                                         \
        static CUIEventType s_EventType;                                                            \
        static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget)                     \
        {                                                                                           \
            return new panorama::CUIEvent0(s_EventType, pTarget ? pTarget->UIPanel() : nullptr);    \
        }                                                                                           \
    }

#define DAC_DECLARE_PANEL_EVENT0(name)                                                                  \
    class name {                                                                                        \
    public:                                                                                             \
        static CUIEventType s_EventType;                                                                \
        static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget)                         \
        {                                                                                               \
            return new panorama::CUIPanelEvent0(s_EventType, pTarget ? pTarget->UIPanel() : nullptr);   \
        }                                                                                               \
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

DAC_DECLARE_EVENT0(DACEvent_10a8ec0);                                       // src: client.dll:0x10a8ec0
DAC_DECLARE_EVENT0(DACEvent_10a8750);                                       // src: client.dll:0x10a8750
DAC_DECLARE_EVENT0(DACEvent_10a8838);                                       // src: client.dll:0x10a8838
DAC_DECLARE_EVENT0(DACShowSocialPanelEvent);                                // src: client.dll:0x10a86d4
DAC_DECLARE_EVENT0(DACLoadoutEvent_10a8f94);                                // src: client.dll:0x10a8f94
DAC_DECLARE_EVENT0(DACEvent_10a8638);                                       // src: client.dll:0x10a8638
DAC_DECLARE_EVENT0(DACShopVisibilityEvent);                                 // src: client.dll:0x10a95d0
DAC_DECLARE_PANEL_EVENT0(DACPanelEvent_10a95e0);                            // src: client.dll:0x10a95e0
DAC_DECLARE_EVENT1(DACEvent_10a861c_Challenge, EventChallengeSlotID_t);     // src: client.dll:0x10a861c
DAC_DECLARE_EVENT1(DACEvent_10a863c_Challenge, EventChallengeSlotID_t);     // src: client.dll:0x10a863c
DAC_DECLARE_EVENT1(DACEvent_10a90d4_Bool, bool);                            // src: client.dll:0x10a90d4

// src: cls CDAC_UI_Popup_Reward (client.dll:0x1ce650, 132 B)
void CDAC_UI_Popup_Reward_Dispatch_1ce650() {
    panorama::UIEngine()->DispatchEventAsync(0.0f, DACEvent_10a8ec0::MakeEvent(nullptr));
}

// src: guess - dispatches zero-arg event and returns true (client.dll:0x1c8bb0, 134 B)
bool DispatchEvent_1c8bb0() {
    panorama::UIEngine()->DispatchEvent(DACEvent_10a8750::MakeEvent(nullptr));
    return true;
}

struct CChallengeSlotHolder {
    void* m_pVtbl;
    uint8_t m_Lead[0x50];
    EventChallengeSlotID_t m_SlotID; // +0x58
};

// src: guess - dispatches challenge slot event (client.dll:0x1c8810, 152 B)
bool DispatchChallengeEvent_1c8810(CChallengeSlotHolder* pSelf) {
    panorama::UIEngine()->DispatchEvent(DACEvent_10a861c_Challenge::MakeEvent(nullptr, pSelf->m_SlotID));
    return true;
}

// src: guess - dispatches challenge slot event (client.dll:0x1c8c40, 152 B)
bool DispatchChallengeEvent_1c8c40(CChallengeSlotHolder* pSelf) {
    panorama::UIEngine()->DispatchEvent(DACEvent_10a863c_Challenge::MakeEvent(nullptr, pSelf->m_SlotID));
    return true;
}

extern void* g_pSingletonGuard_1131b20; // src: client.dll:0x1131b20
extern void* g_pSingleton_1131b28;      // src: client.dll:0x1131b28
extern void InitSingleton_10c150();     // src: client.dll:0x10c150
extern void CallSingleton_1104f0(void* pObj, uint8_t nFlag); // src: client.dll:0x1104f0

// src: guess - ensures singleton then dispatches zero-arg event (client.dll:0x0c7730, 167 B)
bool UpdateSingletonAndDispatch_0c7730(void* pUnused, uint8_t nFlag) {
    if (!g_pSingletonGuard_1131b20)
        InitSingleton_10c150();
    CallSingleton_1104f0(g_pSingleton_1131b28, nFlag);
    panorama::UIEngine()->DispatchEvent(DACEvent_10a8838::MakeEvent(nullptr));
    return true;
}

struct CSingletonFlagHolder {
    uint8_t m_Lead[0x30];
    uint8_t m_bFlag; // +0x30
};

// src: guess - ensures singleton with member flag then dispatches event (client.dll:0x22a2a0, 168 B)
bool UpdateSingletonAndDispatch_22a2a0(CSingletonFlagHolder* pSelf) {
    if (!g_pSingletonGuard_1131b20)
        InitSingleton_10c150();
    CallSingleton_1104f0(g_pSingleton_1131b28, pSelf->m_bFlag);
    panorama::UIEngine()->DispatchEvent(DACShowSocialPanelEvent::MakeEvent(nullptr));
    return true;
}

extern void* GetDialogManager_1c34e0(); // src: client.dll:0x1c34e0
extern void ShowDialog_942360(void* pMgr, const char* pszTitle, const char* pszMsg, const char* pszParam, uint8_t nFlag); // src: client.dll:0x942360
extern const uint8_t g_DefaultDialogFlag_ecfb91; // src: client.dll:0xecfb91

// src: str "#DAC_PurchaseError_NotSignedIn" (client.dll:0x124b70, 175 B)
bool ShowNotSignedInAndDispatch() {
    ShowDialog_942360(GetDialogManager_1c34e0(), "#DAC_SteamLogIn_Title", "#DAC_PurchaseError_NotSignedIn", nullptr, g_DefaultDialogFlag_ecfb91);
    panorama::UIEngine()->DispatchEvent(DACLoadoutEvent_10a8f94::MakeEvent(nullptr));
    return true;
}

class ISoundSystemOps {
public:
    virtual void v000(); virtual void v001(); virtual void v002(); virtual void v003();
    virtual void v004(); virtual void v005(); virtual void v006(); virtual void v007();
    virtual void v008(); virtual void v009(); virtual void v010(); virtual void v011();
    virtual void v012(); virtual void v013(); virtual void v014(); virtual void v015();
    virtual void v016(); virtual void v017(); virtual void v018(); virtual void v019();
    virtual void v020(); virtual void v021(); virtual void v022(); virtual void v023();
    virtual void v024(); virtual void v025(); virtual void v026(); virtual void v027();
    virtual void v028(); virtual void v029(); virtual void v030(); virtual void v031();
    virtual void v032(); virtual void v033(); virtual void v034(); virtual void v035();
    virtual void v036(); virtual void v037(); virtual void v038(); virtual void v039();
    virtual void v040(); virtual void v041(); virtual void v042(); virtual void v043();
    virtual void v044(); virtual void v045(); virtual void v046(); virtual void v047();
    virtual void v048(); virtual void v049(); virtual void v050(); virtual void v051();
    virtual void v052(); virtual void v053(); virtual void v054(); virtual void v055();
    virtual void v056(); virtual void v057(); virtual void v058(); virtual void v059();
    virtual void v060(); virtual void v061(); virtual void v062(); virtual void v063();
    virtual void v064(); virtual void v065();
    virtual void StopSound(uint32_t nHandle, float flFadeTime); // +0x210 (slot 66)
};

extern ISoundSystemOps* g_pSoundSystem_111bd30; // src: client.dll:0x111bd30

// src: cls CDAC_UI_Popup_Map_Challenge
struct CDAC_UI_Popup_Map_Challenge {
    uint8_t m_Lead[0x98];
    uint32_t m_nSoundHandle; // +0x98
    void StopSoundAndDispatch();
};

// src: cls CDAC_UI_Popup_Map_Challenge (client.dll:0x1c8630, 184 B)
void CDAC_UI_Popup_Map_Challenge::StopSoundAndDispatch() {
    if (m_nSoundHandle != 0) {
        g_pSoundSystem_111bd30->StopSound(m_nSoundHandle, 0.35f);
        m_nSoundHandle = 0;
    }
    panorama::UIEngine()->DispatchEvent(DACEvent_10a8638::MakeEvent(nullptr));
}

struct CDACShopState {
    uint8_t m_Lead[0x1b4];
    int32_t m_nCurrent; // +0x1b4 (client.dll:0x1158c54)
    void Reset_655c70(int32_t nId, bool bFlag);
    void Cleanup_65ba00();
};
extern CDACShopState g_ShopState_1158aa0; // src: client.dll:0x1158aa0
extern void NotifyShopState_64f1a0(CDACShopState* pState, int32_t nMode, bool bFlag); // src: client.dll:0x64f1a0

struct CShopItemHolder {
    uint8_t m_Lead[0x34];
    int32_t m_nId;    // +0x34
    uint8_t m_Mid[0x20];
    bool m_bFlag58;   // +0x58
};

// src: guess - resets shop state if matching and dispatches async panel event (client.dll:0x16ab50, 203 B)
bool CloseShopItemAndDispatch(CShopItemHolder* pSelf) {
    if (g_ShopState_1158aa0.m_nCurrent == pSelf->m_nId && pSelf->m_nId != -1)
        g_ShopState_1158aa0.Reset_655c70(-1, false);
    panorama::UIEngine()->DispatchEventAsync(0.0f, DACPanelEvent_10a95e0::MakeEvent(nullptr));
    if (pSelf->m_bFlag58) {
        g_ShopState_1158aa0.Cleanup_65ba00();
        pSelf->m_bFlag58 = false;
    }
    return true;
}

class CDAC_UI_Popup_Base {
public:
    virtual ~CDAC_UI_Popup_Base(); // src: client.dll:0x93f330
};

// src: RTTI .?AVCDAC_UI_Popup_BattlepassPurchase@@
class CDAC_UI_Popup_BattlepassPurchase : public CDAC_UI_Popup_Base {
public:
    uint8_t m_Fields[0x80];
    virtual ~CDAC_UI_Popup_BattlepassPurchase() override; // src: client.dll:0x1b1480
};

// src: RTTI .?AVCDAC_UI_Popup_BattlepassPurchase@@ (client.dll:0x1b1480, 206 B)
CDAC_UI_Popup_BattlepassPurchase::~CDAC_UI_Popup_BattlepassPurchase() {
    panorama::UIEngine()->DispatchEventAsync(0.25f, DACEvent_10a90d4_Bool::MakeEvent(nullptr, false));
}

class CPanelClassOps {
public:
    virtual void v000(); virtual void v001(); virtual void v002(); virtual void v003();
    virtual void v004(); virtual void v005(); virtual void v006(); virtual void v007();
    virtual void v008(); virtual void v009(); virtual void v010(); virtual void v011();
    virtual void v012(); virtual void v013(); virtual void v014(); virtual void v015();
    virtual void v016(); virtual void v017(); virtual void v018(); virtual void v019();
    virtual void v020(); virtual void v021(); virtual void v022(); virtual void v023();
    virtual void v024(); virtual void v025(); virtual void v026(); virtual void v027();
    virtual void v028(); virtual void v029(); virtual void v030(); virtual void v031();
    virtual void v032(); virtual void v033(); virtual void v034(); virtual void v035();
    virtual void v036(); virtual void v037(); virtual void v038(); virtual void v039();
    virtual void v040(); virtual void v041(); virtual void v042(); virtual void v043();
    virtual void v044(); virtual void v045(); virtual void v046(); virtual void v047();
    virtual void v048(); virtual void v049(); virtual void v050(); virtual void v051();
    virtual void v052(); virtual void v053(); virtual void v054(); virtual void v055();
    virtual void v056(); virtual void v057(); virtual void v058(); virtual void v059();
    virtual void v060(); virtual void v061(); virtual void v062(); virtual void v063();
    virtual void v064(); virtual void v065(); virtual void v066(); virtual void v067();
    virtual void v068(); virtual void v069(); virtual void v070(); virtual void v071();
    virtual void v072(); virtual void v073(); virtual void v074(); virtual void v075();
    virtual void v076(); virtual void v077(); virtual void v078(); virtual void v079();
    virtual void v080(); virtual void v081(); virtual void v082(); virtual void v083();
    virtual void v084(); virtual void v085(); virtual void v086(); virtual void v087();
    virtual void v088(); virtual void v089(); virtual void v090(); virtual void v091();
    virtual void v092(); virtual void v093(); virtual void v094(); virtual void v095();
    virtual void v096(); virtual void v097(); virtual void v098(); virtual void v099();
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
    virtual void SetHasClass(const char* pszClass, bool bHasClass); // +0x4e0 (slot 156)
};

struct CDACGlobals_114ce68 {
    uint8_t m_Lead[0x54];
    float m_flDelay; // +0x54
};
extern CDACGlobals_114ce68* g_pGlobals_114ce68; // src: client.dll:0x114ce68
extern panorama::IUIEvent* MakeEvent_22b020(void* pSelf); // src: client.dll:0x22b020

struct CShopOverlayHolder {
    void* m_pVtbl;
    CPanelClassOps* m_pPanel; // +0x08
    uint8_t m_Fields[0x5a];
    bool m_bFlag6a;           // +0x6a
};

// src: str "Visible" (client.dll:0x22c7d0, 258 B)
bool OpenShopOverlayAndDispatch(CShopOverlayHolder* pSelf) {
    pSelf->m_pPanel->SetHasClass("Visible", true);
    panorama::UIEngine()->DispatchEvent(DACShopVisibilityEvent::MakeEvent(nullptr));
    NotifyShopState_64f1a0(&g_ShopState_1158aa0, 3, true);
    panorama::IUIEngine* pEng = panorama::UIEngine();
    pSelf->m_bFlag6a = false;
    float flDelay = g_pGlobals_114ce68->m_flDelay;
    pEng->DispatchEventAsync(flDelay, MakeEvent_22b020(pSelf));
    return true;
}
