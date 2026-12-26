// src: client.dll batch 22 (gem-w4 r13) - Panorama CUIEvent0/1/2 dispatchers
// Canonical game recipe: --profile valve --toolset 14.29.30148 -- /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include

#include <stdint.h>
#include "source2/panorama_event_parse.h"

namespace panorama {

class IUISoundSystem {
public:
    virtual void v00();
    virtual void PlaySoundEffect(const char* pszSound, uint8_t nType, float flParam3, float flVolume, float flPitch); // +0x08
};

} // namespace panorama

class PlayerSlot_t {
public:
    PlayerSlot_t() : m_nSlot(0) {}
    explicit PlayerSlot_t(uint8_t nSlot) : m_nSlot(nSlot) {}
    uint8_t m_nSlot;
};

class item_definition_index_t {
public:
    item_definition_index_t() : m_nValue(0) {}
    explicit item_definition_index_t(uint32_t nVal) : m_nValue(nVal) {}
    uint32_t m_nValue;
};

enum EDACGameMode : int32_t {};

#define DAC_DECLARE_EVENT0(name)                                                                    \
    class name {                                                                                    \
    public:                                                                                         \
        static CUIEventType s_EventType;                                                            \
        static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget)                     \
        {                                                                                           \
            return new panorama::CUIEvent0(s_EventType, pTarget ? pTarget->UIPanel() : nullptr);    \
        }                                                                                           \
    }

#define DAC_DECLARE_EVENT1(name, T0)                                                                    \
    class name {                                                                                        \
    public:                                                                                             \
        static CUIEventType s_EventType;                                                                \
        static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, T0 a0)                  \
        {                                                                                               \
            return new panorama::CUIEvent1<T0>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, a0);\
        }                                                                                               \
    }

#define DAC_DECLARE_EVENT2(name, T0, T1)                                                                        \
    class name {                                                                                                \
    public:                                                                                                     \
        static CUIEventType s_EventType;                                                                        \
        static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, T0 a0, T1 a1)                   \
        {                                                                                                       \
            return new panorama::CUIEvent2<T0, T1>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, a0, a1);\
        }                                                                                                       \
    }

DAC_DECLARE_EVENT1(DACEvent_10a8860_Bool, bool);                        // src: client.dll:0x10a8860
DAC_DECLARE_EVENT2(DACPlayerReceivedUnitFromDuos, uint32_t, int32_t);   // src: client.dll:0x10a8c7c
DAC_DECLARE_EVENT0(DACEvent_10a8e74);                                   // src: client.dll:0x10a8e74
DAC_DECLARE_EVENT1(DACEvent_10a8578_ItemDef, item_definition_index_t);  // src: client.dll:0x10a8578
DAC_DECLARE_EVENT1(DACEvent_10a8754_GameMode, EDACGameMode);            // src: client.dll:0x10a8754
DAC_DECLARE_EVENT0(DACShopVisibilityEvent);                             // src: client.dll:0x10a95d0
DAC_DECLARE_EVENT1(DACEvent_104c260_Int, int32_t);                      // src: client.dll:0x104c260
DAC_DECLARE_EVENT1(DACEvent_104c264_Int, int32_t);                      // src: client.dll:0x104c264
DAC_DECLARE_EVENT0(DACEvent_10a933c);                                   // src: client.dll:0x10a933c
DAC_DECLARE_EVENT2(DACEvent_10a8ba8_IntSlot, int32_t, PlayerSlot_t);    // src: client.dll:0x10a8ba8
DAC_DECLARE_EVENT0(DACEvent_10a8840);                                   // src: client.dll:0x10a8840

// src: guess - dispatches async bool(true) after 0.4s (client.dll:0x0b1a90, 144 B)
bool DispatchAsyncTrue_0b1a90() {
    panorama::UIEngine()->DispatchEventAsync(0.4f, DACEvent_10a8860_Bool::MakeEvent(nullptr, true));
    return true;
}

struct CMsgPlayerRecievedUnitFromDuosPartner {
    void* m_pVtbl;
    uint64_t m_nMeta;
    uint64_t m_nCachedSize;
    uint32_t m_nUnitID; // +0x18
};

// src: cls CGameMsg_k_EMsgPlayerRecievedUnitFromDuosPartner (client.dll:0x66d7e0, 161 B)
void CGameMsg_k_EMsgPlayerRecievedUnitFromDuosPartner_Dispatch(void* pSelf, const CMsgPlayerRecievedUnitFromDuosPartner* pMsg) {
    panorama::UIEngine()->DispatchEventAsync(
        0.25f, DACPlayerReceivedUnitFromDuos::MakeEvent(nullptr, pMsg->m_nUnitID, 0));
}

// src: client.dll:0xaf6830
extern void HidePanelWithFade(void* pPanel, float flDelay);

class CPanelScroller {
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
    virtual void v076(); virtual void v077(); virtual void v078();
    virtual void ScrollToChild(void* pChild, float flDuration); // +0x278 (slot 79)
};

struct CPanelWithChild {
    void* m_pVtbl;
    void* m_pPanel;
    void* m_pField10;
    void* m_pField18;
    void* m_pField20;
    void* m_pField28;
    void* m_pField30;
    void* m_pField38;
    void* m_pField40;
    CPanelScroller* m_pChild; // +0x48
};

// src: guess - dispatches zero-arg event and scrolls/hides (client.dll:0x1c23d0, 194 B)
bool DispatchAndScroll_1c23d0(CPanelWithChild* pSelf) {
    panorama::UIEngine()->DispatchEvent(DACEvent_10a8e74::MakeEvent(nullptr));
    CPanelScroller* pChild = pSelf->m_pChild;
    if (pChild)
        pChild->ScrollToChild(pSelf, 0.0f);
    else
        HidePanelWithFade(pSelf, 0.0f);
    return true;
}

class CDACPanelOps22 {
public:
    virtual void v000(); virtual void v001(); virtual void v002(); virtual void v003();
    virtual void v004(); virtual void v005(); virtual void v006(); virtual void v007();
    virtual void v008(); virtual void v009(); virtual void v010(); virtual void v011();
    virtual void v012(); virtual void v013(); virtual void v014(); virtual void v015();
    virtual void v016(); virtual void v017(); virtual void v018(); virtual void v019();
    virtual void v020(); virtual void v021(); virtual void v022(); virtual void v023();
    virtual void v024(); virtual void v025(); virtual void v026();
    virtual panorama::IUIPanel* GetParent();                           // +0x0d8 (slot 27)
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
    virtual void v148(); virtual void v149();
    virtual bool BHasClass(const char* pszClass);                      // +0x4b0 (slot 150)
    virtual void v151(); virtual void v152(); virtual void v153();
    virtual void v154(); virtual void v155();
    virtual void SetHasClass(const char* pszClass, bool bHasClass);    // +0x4e0 (slot 156)
    virtual void v157(); virtual void v158(); virtual void v159();
    virtual void v160(); virtual void v161(); virtual void v162(); virtual void v163();
    virtual void v164(); virtual void v165(); virtual void v166(); virtual void v167();
    virtual void v168(); virtual void v169(); virtual void v170(); virtual void v171();
    virtual void v172(); virtual void v173(); virtual void v174(); virtual void v175();
    virtual void v176(); virtual void v177(); virtual void v178(); virtual void v179();
    virtual void v180(); virtual void v181(); virtual void v182(); virtual void v183();
    virtual void v184(); virtual void v185(); virtual void v186(); virtual void v187();
    virtual void v188(); virtual void v189(); virtual void v190(); virtual void v191();
    virtual void v192(); virtual void v193(); virtual void v194(); virtual void v195();
    virtual void v196(); virtual void v197(); virtual void v198(); virtual void v199();
    virtual void v200(); virtual void v201(); virtual void v202();
    virtual void SetAcceptsFocus(bool bAccepts);                       // +0x658 (slot 203)
};

extern void RefreshEquipPanel_1e0bd0(void* pSelf); // src: client.dll:0x1e0bd0

struct CEquipProgressHolder {
    void* m_pVtbl;
    CDACPanelOps22* m_pPanel; // +0x08
    void* m_pField10;
    void* m_pField18;
    uint32_t m_nField20;
    bool m_bEquipInProgress;  // +0x24
};

// src: str "EquipInProgress" (client.dll:0x1e0fd0, 203 B)
bool OnEquipComplete(CEquipProgressHolder* pSelf, void* pUnused, item_definition_index_t itemDef) {
    panorama::UIEngine()->DispatchEventAsync(0.05f, DACEvent_10a8578_ItemDef::MakeEvent(nullptr, itemDef));
    pSelf->m_bEquipInProgress = false;
    pSelf->m_pPanel->SetHasClass("EquipInProgress", false);
    RefreshEquipPanel_1e0bd0(pSelf);
    return true;
}

extern panorama::IUIEvent* MakeParentEvent_1d48c0(panorama::IUIPanelClient* pClient, const uint16_t* pSym); // src: client.dll:0x1d48c0
extern uint16_t g_Sym_d08df0; // src: client.dll:0xd08df0

struct CGameModePanelHolder {
    void* m_pVtbl;
    CDACPanelOps22* m_pPanel; // +0x08
};

// src: guess - dispatches parent event and mode=1 event (client.dll:0x2405f0, 215 B)
bool OnGameModeActivate(CGameModePanelHolder* pSelf) {
    panorama::IUIEngine* pEngine = panorama::UIEngine();
    panorama::IUIPanel* pParent = pSelf->m_pPanel->GetParent();
    panorama::IUIPanelClient* pClient = pParent ? pParent->ClientPtr() : nullptr;
    pEngine->DispatchEvent(MakeParentEvent_1d48c0(pClient, &g_Sym_d08df0));
    panorama::UIEngine()->DispatchEvent(DACEvent_10a8754_GameMode::MakeEvent(nullptr, static_cast<EDACGameMode>(1)));
    return true;
}

extern uint8_t g_ShopAudioState_1158aa0; // src: client.dll:0x1158aa0
extern void NotifyShopState_64f1a0(uint8_t* pState, int32_t nMode, int32_t nArg); // src: client.dll:0x64f1a0

// src: str "Shop.Unavailable" (client.dll:0x1df6f0, 286 B)
bool OnCloseShopIfVisible(CGameModePanelHolder* pSelf) {
    if (pSelf->m_pPanel->BHasClass("Visible")) {
        pSelf->m_pPanel->SetAcceptsFocus(false);
        panorama::UIEngine()->UISoundSystem()->PlaySoundEffect("Shop.Unavailable", 2, 1.0f, 0.5f, 1.0f);
        pSelf->m_pPanel->SetHasClass("Visible", false);
        panorama::UIEngine()->DispatchEvent(DACShopVisibilityEvent::MakeEvent(nullptr));
        NotifyShopState_64f1a0(&g_ShopAudioState_1158aa0, 3, 0);
    }
    return true;
}

extern panorama::IUIEvent* MakeSiblingEvent_091f50(void* pSelf); // src: client.dll:0x091f50

struct CTargetIntEventHolder {
    void* m_pVtbl;
    void* m_pField08;
    void* m_pField10;
    void* m_pField18;
    void* m_pField20;
    panorama::IUIPanelClient* m_pTarget; // +0x28
};

// src: guess - dispatches targeted int event then sibling event (client.dll:0x092a60, 307 B)
bool DispatchTargetIntEvent_092a60(CTargetIntEventHolder* pSelf, int32_t nVal) {
    panorama::UIEngine()->DispatchEvent(DACEvent_104c260_Int::MakeEvent(pSelf->m_pTarget, nVal));
    panorama::UIEngine()->DispatchEvent(MakeSiblingEvent_091f50(pSelf));
    return true;
}

// src: guess - dispatches targeted int event then sibling event (client.dll:0x092ba0, 307 B)
bool DispatchTargetIntEvent_092ba0(CTargetIntEventHolder* pSelf, int32_t nVal) {
    panorama::UIEngine()->DispatchEvent(DACEvent_104c264_Int::MakeEvent(pSelf->m_pTarget, nVal));
    panorama::UIEngine()->DispatchEvent(MakeSiblingEvent_091f50(pSelf));
    return true;
}

struct CPopupOverlayHolder {
    void* m_pVtbl;
    CDACPanelOps22* m_pPanel; // +0x08
    void* m_pFields[14];
    panorama::CPanelPtr<panorama::CPanel2D> m_hOverlay; // +0x80
};

// src: str "Visible" (client.dll:0x217530, 340 B)
void ShowOverlayAndDispatch(CPopupOverlayHolder* pSelf) {
    if (pSelf->m_hOverlay.Get()) {
        pSelf->m_pPanel->SetHasClass("Visible", true);
        HidePanelWithFade(pSelf->m_hOverlay.Get(), 0.0f);
    }
    panorama::UIEngine()->DispatchEvent(DACShopVisibilityEvent::MakeEvent(nullptr));
}

struct CDACPlayerEntryInfo {
    uint8_t m_BaseFields[0xcc];
    uint32_t m_nAccountID; // +0xcc
    uint8_t m_ExtraFields[0x54];
    bool m_bActive;        // +0x124
};

struct CDACPlayerSlotEntry {
    PlayerSlot_t m_Slot;           // +0x00
    CDACPlayerEntryInfo* m_pInfo;  // +0x08
    int32_t m_nIndex;              // +0x10
};

struct CDACPlayerList {
    CDACPlayerSlotEntry* m_pMemory;
    int32_t m_nAllocCount;
    int32_t m_nGrowSize;
    int32_t m_nCount;
};

extern bool g_bIsBotMode_115a341;        // src: client.dll:0x115a341
extern uint32_t g_nLocalAccount_10c9e2b; // src: client.dll:0x10c9e2b
extern CDACPlayerList g_Players_115a430; // src: client.dll:0x115a430

// src: guess - dispatches refresh and local player slot event (client.dll:0x1e69c0, 411 B)
void DispatchLocalPlayerSlot_1e69c0() {
    panorama::UIEngine()->DispatchEventAsync(0.0f, DACEvent_10a933c::MakeEvent(nullptr));
    PlayerSlot_t slot;
    uint32_t nAccountID = g_bIsBotMode_115a341 ? 123456u : g_nLocalAccount_10c9e2b;
    if (nAccountID != 0) {
        for (int32_t i = 0; i < g_Players_115a430.m_nCount; ++i) {
            if (i >= 0 && i < g_Players_115a430.m_nCount && g_Players_115a430.m_pMemory[i].m_nIndex >= -1) {
                CDACPlayerEntryInfo* pInfo = g_Players_115a430.m_pMemory[i].m_pInfo;
                if (pInfo->m_bActive && pInfo->m_nAccountID == nAccountID) {
                    slot = g_Players_115a430.m_pMemory[i].m_Slot;
                    break;
                }
            }
        }
    }
    panorama::UIEngine()->DispatchEventAsync(0.1f, DACEvent_10a8ba8_IntSlot::MakeEvent(nullptr, 42, slot));
}

struct CLengthValue {
    float m_flValue;
    int32_t m_nType;
};

class CPanoramaStyleOps {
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
    virtual void SetWidth(CLengthValue val); // +0x200 (slot 64)
};

class CPanoramaLayoutPanelOps {
public:
    virtual void v000(); virtual void v001(); virtual void v002(); virtual void v003();
    virtual void v004(); virtual void v005(); virtual void v006(); virtual void v007();
    virtual void v008(); virtual void v009(); virtual void v010(); virtual void v011();
    virtual void v012(); virtual void v013(); virtual void v014(); virtual void v015();
    virtual void v016(); virtual void v017(); virtual void v018(); virtual void v019();
    virtual void v020(); virtual void v021(); virtual void v022(); virtual void v023();
    virtual void v024(); virtual void v025(); virtual void v026();
    virtual panorama::IUIPanel* GetParent();             // +0x0d8 (slot 27)
    virtual void v028(); virtual void v029(); virtual void v030(); virtual void v031();
    virtual void v032(); virtual void v033(); virtual void v034(); virtual void v035();
    virtual void v036(); virtual void v037(); virtual void v038(); virtual void v039();
    virtual void v040(); virtual void v041(); virtual void v042(); virtual void v043();
    virtual void v044(); virtual void v045(); virtual void v046(); virtual void v047();
    virtual void v048(); virtual void v049(); virtual void v050(); virtual void v051();
    virtual void v052(); virtual void v053();
    virtual int32_t GetChildCount();                     // +0x1b0 (slot 54)
    virtual panorama::IUIPanel* GetChild(int32_t idx);   // +0x1b8 (slot 55)
    virtual void v056(); virtual void v057(); virtual void v058(); virtual void v059();
    virtual void v060(); virtual void v061(); virtual void v062(); virtual void v063();
    virtual void v064(); virtual void v065(); virtual void v066(); virtual void v067();
    virtual void v068();
    virtual CPanoramaStyleOps* GetStyle();               // +0x228 (slot 69)
    virtual void v070(); virtual void v071(); virtual void v072(); virtual void v073();
    virtual void v074(); virtual void v075(); virtual void v076(); virtual void v077();
    virtual void v078(); virtual void v079(); virtual void v080(); virtual void v081();
    virtual void v082(); virtual void v083(); virtual void v084(); virtual void v085();
    virtual void v086(); virtual void v087(); virtual void v088(); virtual void v089();
    virtual void v090(); virtual void v091(); virtual void v092(); virtual void v093();
    virtual void v094(); virtual void v095(); virtual void v096(); virtual void v097();
    virtual void v098(); virtual void v099();
    virtual float GetActualLayoutWidth();                // +0x320 (slot 100)
    virtual void v101(); virtual void v102(); virtual void v103(); virtual void v104();
    virtual void v105(); virtual void v106(); virtual void v107(); virtual void v108();
    virtual float GetActualUIScaleX();                   // +0x368 (slot 109)
};

struct CLengthPanelClient : public panorama::IUIPanelClient {
    CPanoramaLayoutPanelOps* m_pPanel; // +0x08
    void* m_pField10;
    void* m_pField18;
    void* m_pField20;
    CLengthPanelClient* m_pContainer;  // +0x28
};

// src: guess - resizes children to parent width / scale and dispatches event (client.dll:0x0e2970, 449 B)
bool LayoutChildrenAndDispatch_0e2970(CLengthPanelClient* pSelf) {
    panorama::IUIPanel* pP1 = pSelf->m_pPanel->GetParent();
    float flWidth = static_cast<CLengthPanelClient*>(pP1 ? pP1->ClientPtr() : nullptr)->m_pPanel->GetActualLayoutWidth();
    panorama::IUIPanel* pP2 = pSelf->m_pPanel->GetParent();
    float flScale = static_cast<CLengthPanelClient*>(pP2 ? pP2->ClientPtr() : nullptr)->m_pPanel->GetActualUIScaleX();
    float flTarget = flWidth / flScale;
    for (int32_t i = 0; i < pSelf->m_pContainer->m_pPanel->GetChildCount(); ++i) {
        panorama::IUIPanel* pChild = pSelf->m_pContainer->m_pPanel->GetChild(i);
        CLengthValue val = { flTarget, 1 };
        static_cast<CLengthPanelClient*>(pChild ? pChild->ClientPtr() : nullptr)->m_pPanel->GetStyle()->SetWidth(val);
    }
    panorama::UIEngine()->DispatchEventAsync(0.1f, DACEvent_10a8840::MakeEvent(pSelf));
    return true;
}
