// src: client.dll batch 21 (gem-w4 r13) - Panorama CUIEvent0..6 / CGameMsg_* dispatchers
// Canonical game recipe: --profile valve --toolset 14.29.30148 -- /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include

#include <stdint.h>
#include "source2/panorama_event_parse.h"

extern "C" __declspec(dllimport) double __cdecl V_atof(const char* pString); // src: imp:tier0.dll!V_atof

namespace panorama {

class IUISoundSystem {
public:
    virtual void v00();
    virtual void PlaySoundEffect(const char* pszSound, uint8_t nType, float flParam3, float flVolume, float flPitch); // +0x08
};

template <typename T0, typename T1, typename T2, typename T3>
class CUIEvent4 : public CUIEventBase {
public:
    typename CUIEventArgTraits<T0>::StorageType m_Arg0;
    typename CUIEventArgTraits<T1>::StorageType m_Arg1;
    typename CUIEventArgTraits<T2>::StorageType m_Arg2;
    typename CUIEventArgTraits<T3>::StorageType m_Arg3;
    CUIEvent4(CUIEventType eventType, const IUIPanel* pTarget, T0 a0, T1 a1, T2 a2, T3 a3)
        : CUIEventBase(eventType, pTarget) {
        UIEventArgSet(m_Arg0, a0);
        UIEventArgSet(m_Arg1, a1);
        UIEventArgSet(m_Arg2, a2);
        UIEventArgSet(m_Arg3, a3);
    }
    virtual ~CUIEvent4() override {
        CUIEventArgTraits<T0>::Clear(m_Arg0);
        CUIEventArgTraits<T1>::Clear(m_Arg1);
        CUIEventArgTraits<T2>::Clear(m_Arg2);
        CUIEventArgTraits<T3>::Clear(m_Arg3);
    }
    virtual IUIEvent* Clone() const override {
        return new CUIEvent4<T0, T1, T2, T3>(GetEventType(), GetTargetPanelPtr().Get(),
                                             CUIEventArgTraits<T0>::ToArg(m_Arg0), CUIEventArgTraits<T1>::ToArg(m_Arg1),
                                             CUIEventArgTraits<T2>::ToArg(m_Arg2), CUIEventArgTraits<T3>::ToArg(m_Arg3));
    }
    virtual bool Dispatch(const CUtlAbstractDelegate& del) const override {
        CUtlDelegate<bool(T0, T1, T2, T3)> fn(del);
        return fn(CUIEventArgTraits<T0>::ToArg(m_Arg0), CUIEventArgTraits<T1>::ToArg(m_Arg1),
                  CUIEventArgTraits<T2>::ToArg(m_Arg2), CUIEventArgTraits<T3>::ToArg(m_Arg3));
    }
};

template <typename T0, typename T1, typename T2, typename T3, typename T4>
class CUIEvent5 : public CUIEventBase {
public:
    typename CUIEventArgTraits<T0>::StorageType m_Arg0;
    typename CUIEventArgTraits<T1>::StorageType m_Arg1;
    typename CUIEventArgTraits<T2>::StorageType m_Arg2;
    typename CUIEventArgTraits<T3>::StorageType m_Arg3;
    typename CUIEventArgTraits<T4>::StorageType m_Arg4;
    CUIEvent5(CUIEventType eventType, const IUIPanel* pTarget, T0 a0, T1 a1, T2 a2, T3 a3, T4 a4)
        : CUIEventBase(eventType, pTarget) {
        UIEventArgSet(m_Arg0, a0);
        UIEventArgSet(m_Arg1, a1);
        UIEventArgSet(m_Arg2, a2);
        UIEventArgSet(m_Arg3, a3);
        UIEventArgSet(m_Arg4, a4);
    }
    virtual ~CUIEvent5() override {
        CUIEventArgTraits<T0>::Clear(m_Arg0);
        CUIEventArgTraits<T1>::Clear(m_Arg1);
        CUIEventArgTraits<T2>::Clear(m_Arg2);
        CUIEventArgTraits<T3>::Clear(m_Arg3);
        CUIEventArgTraits<T4>::Clear(m_Arg4);
    }
    virtual IUIEvent* Clone() const override {
        return new CUIEvent5<T0, T1, T2, T3, T4>(GetEventType(), GetTargetPanelPtr().Get(),
                                                 CUIEventArgTraits<T0>::ToArg(m_Arg0), CUIEventArgTraits<T1>::ToArg(m_Arg1),
                                                 CUIEventArgTraits<T2>::ToArg(m_Arg2), CUIEventArgTraits<T3>::ToArg(m_Arg3),
                                                 CUIEventArgTraits<T4>::ToArg(m_Arg4));
    }
    virtual bool Dispatch(const CUtlAbstractDelegate& del) const override {
        CUtlDelegate<bool(T0, T1, T2, T3, T4)> fn(del);
        return fn(CUIEventArgTraits<T0>::ToArg(m_Arg0), CUIEventArgTraits<T1>::ToArg(m_Arg1),
                  CUIEventArgTraits<T2>::ToArg(m_Arg2), CUIEventArgTraits<T3>::ToArg(m_Arg3),
                  CUIEventArgTraits<T4>::ToArg(m_Arg4));
    }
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

enum EDuosMessageType : uint32_t {};
enum EDuosMessageTargetType : uint32_t {};
enum EDACGlobalLoadoutSlot : uint32_t {};

class DACEquipSubSlot_t {
public:
    DACEquipSubSlot_t() : m_nValue(0) {}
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

#define DAC_DECLARE_EVENT1(name, T0)                                                                            \
    class name {                                                                                                \
    public:                                                                                                     \
        static CUIEventType s_EventType;                                                                        \
        static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, T0 a0)                          \
        {                                                                                                       \
            return new panorama::CUIEvent1<T0>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, a0);        \
        }                                                                                                       \
    }

#define DAC_DECLARE_EVENT2(name, T0, T1)                                                                        \
    class name {                                                                                                \
    public:                                                                                                     \
        static CUIEventType s_EventType;                                                                        \
        static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, T0 a0, T1 a1)                   \
        {                                                                                                       \
            return new panorama::CUIEvent2<T0, T1>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, a0, a1); \
        }                                                                                                       \
    }

#define DAC_DECLARE_EVENT3(name, T0, T1, T2)                                                                                \
    class name {                                                                                                            \
    public:                                                                                                                 \
        static CUIEventType s_EventType;                                                                                    \
        static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, T0 a0, T1 a1, T2 a2)                        \
        {                                                                                                                   \
            return new panorama::CUIEvent3<T0, T1, T2>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, a0, a1, a2);    \
        }                                                                                                                   \
    }

#define DAC_DECLARE_EVENT4(name, T0, T1, T2, T3)                                                                                \
    class name {                                                                                                                \
    public:                                                                                                                     \
        static CUIEventType s_EventType;                                                                                        \
        static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, T0 a0, T1 a1, T2 a2, T3 a3)                     \
        {                                                                                                                       \
            return new panorama::CUIEvent4<T0, T1, T2, T3>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, a0, a1, a2, a3); \
        }                                                                                                                       \
    }

#define DAC_DECLARE_EVENT5(name, T0, T1, T2, T3, T4)                                                                                    \
    class name {                                                                                                                        \
    public:                                                                                                                             \
        static CUIEventType s_EventType;                                                                                                \
        static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, T0 a0, T1 a1, T2 a2, T3 a3, T4 a4)                      \
        {                                                                                                                               \
            return new panorama::CUIEvent5<T0, T1, T2, T3, T4>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, a0, a1, a2, a3, a4); \
        }                                                                                                                               \
    }

#define DAC_DECLARE_EVENT6(name, T0, T1, T2, T3, T4, T5)                                                                                        \
    class name {                                                                                                                                \
    public:                                                                                                                                     \
        static CUIEventType s_EventType;                                                                                                        \
        static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, T0 a0, T1 a1, T2 a2, T3 a3, T4 a4, T5 a5)                       \
        {                                                                                                                                       \
            return new panorama::CUIEvent6<T0, T1, T2, T3, T4, T5>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, a0, a1, a2, a3, a4, a5); \
        }                                                                                                                                       \
    }

// Event type declarations (src: client.dll .data RVAs)
DAC_DECLARE_EVENT0(DACEvent_10a8e98);           // src: client.dll:0x10a8e98
DAC_DECLARE_EVENT0(DACEvent_10a8ea0);           // src: client.dll:0x10a8ea0
DAC_DECLARE_EVENT0(UIRootEvent_10c9c1c);        // src: client.dll:0x10c9c1c
DAC_DECLARE_EVENT0(UIRootEvent_10c9c20);        // src: client.dll:0x10c9c20
DAC_DECLARE_EVENT0(DACPortraitEvent_10a937c);   // src: client.dll:0x10a937c
DAC_DECLARE_EVENT0(DACPortraitEvent_10a944c);   // src: client.dll:0x10a944c
DAC_DECLARE_EVENT0(DACPortraitEvent_10a9450);   // src: client.dll:0x10a9450
DAC_DECLARE_EVENT0(DACClientSimEvent_10a8fa8);  // src: client.dll:0x10a8fa8
DAC_DECLARE_EVENT0(DACUnderlordTabEvent);       // src: client.dll:0x10a95cc
DAC_DECLARE_EVENT0(DACEvent_10a8624);           // src: client.dll:0x10a8624
DAC_DECLARE_EVENT0(DACShowIntroEvent);          // src: client.dll:0x10a8cd4
DAC_DECLARE_EVENT0(DACShowSocialPanelEvent);    // src: client.dll:0x10a86d4
DAC_DECLARE_EVENT0(DACLoadoutEvent_10a8710);    // src: client.dll:0x10a8710
DAC_DECLARE_EVENT0(DACLoadoutEvent_10a8f94);    // src: client.dll:0x10a8f94
DAC_DECLARE_EVENT0(DACEvent_10a968c);           // src: client.dll:0x10a968c
DAC_DECLARE_EVENT0(DACEvent_10a9688);           // src: client.dll:0x10a9688

DAC_DECLARE_EVENT1(DACEvent_10a9364_Float, float);                  // src: client.dll:0x10a9364
DAC_DECLARE_EVENT1(DACCombatStateEvent_Int, int32_t);               // src: client.dll:0x10a8d40
DAC_DECLARE_EVENT1(DACPanelSelectEvent_Int, int32_t);               // src: client.dll:0x10a8bfc
DAC_DECLARE_EVENT2(DACItemEquipEvent, item_definition_index_t, bool); // src: client.dll:0x10a8704
DAC_DECLARE_EVENT3(DACPlayerSelectedTalent, uint32_t, PlayerSlot_t, item_definition_index_t); // src: client.dll:0x10a8c94
DAC_DECLARE_EVENT3(DACBattlePassEquipEvent, item_definition_index_t, EDACGlobalLoadoutSlot, DACEquipSubSlot_t); // src: client.dll:0x10a9454
DAC_DECLARE_EVENT4(DACTeammateDuosMessage, uint32_t, EDuosMessageType, EDuosMessageTargetType, uint32_t); // src: client.dll:0x10a8bd0
DAC_DECLARE_EVENT4(DACItemChangedOwner, uint32_t, PlayerSlot_t, PlayerSlot_t, uint32_t); // src: client.dll:0x10a8c8c
DAC_DECLARE_EVENT5(DACPlayerEliminated, uint32_t, PlayerSlot_t, uint32_t, PlayerSlot_t, bool); // src: client.dll:0x10a8c98
DAC_DECLARE_EVENT6(DACPlayerCombinedHero, uint32_t, PlayerSlot_t, uint32_t, uint32_t, uint32_t, bool); // src: client.dll:0x10a8c78

// client.dll:0x178c00 (137 B). src: change callback of the console variable "dac_ui_layout_mode" (client.dll:0x13f7b). guess: name
void OnUILayoutModeChanged(void* pConVar, const int* pNewValue) {
    panorama::IUIEngine* pEngine = panorama::UIEngine();
    if (pEngine)
        pEngine->DispatchEvent(DACEvent_10a8e98::MakeEvent(nullptr));
}

// client.dll:0x178c90 (137 B). src: change callback of the console variable "dac_ui_input_mode" (client.dll:0x1403b). guess: name
void OnUIInputModeChanged(void* pConVar, const int* pNewValue) {
    panorama::IUIEngine* pEngine = panorama::UIEngine();
    if (pEngine)
        pEngine->DispatchEvent(DACEvent_10a8ea0::MakeEvent(nullptr));
}

// src: cls CUIRootGameSystem (client.dll:0x943eb0, 137 B)
void CUIRootGameSystem_Dispatch_943eb0() {
    panorama::IUIEngine* pEngine = panorama::UIEngine();
    if (pEngine)
        pEngine->DispatchEvent(UIRootEvent_10c9c1c::MakeEvent(nullptr));
}

// src: cls CUIRootGameSystem (client.dll:0x943f40, 137 B)
void CUIRootGameSystem_Dispatch_943f40() {
    panorama::IUIEngine* pEngine = panorama::UIEngine();
    if (pEngine)
        pEngine->DispatchEvent(UIRootEvent_10c9c20::MakeEvent(nullptr));
}

// src: cls CDACPortraitWorldSystem
struct CDACPortraitWorldSystem {
    uint8_t m_Lead[0x11];
    bool m_bActive; // +0x11
    void OnEnterActive();
    void OnLeaveActive();
    void OnFlagEvent(const uint8_t* pFlagPayload);
};

// src: cls CDACPortraitWorldSystem (client.dll:0x1f3a30, 141 B)
void CDACPortraitWorldSystem::OnEnterActive() {
    panorama::IUIEngine* pEngine = panorama::UIEngine();
    m_bActive = true;
    if (pEngine)
        pEngine->DispatchEvent(DACPortraitEvent_10a937c::MakeEvent(nullptr));
}

// src: cls CDACPortraitWorldSystem (client.dll:0x1f3ac0, 141 B)
void CDACPortraitWorldSystem::OnLeaveActive() {
    panorama::IUIEngine* pEngine = panorama::UIEngine();
    m_bActive = false;
    if (pEngine)
        pEngine->DispatchEvent(DACPortraitEvent_10a944c::MakeEvent(nullptr));
}

// src: cls CDACClientSimulation
struct CDACClientSimulation {
    void* m_pVtbl;
    uint32_t m_nSimFields[0x77c / 4];
    int32_t m_nState; // +0x784
    void ResetAndDispatch();
};

// src: cls CDACClientSimulation (client.dll:0x66c7d0, 142 B)
void CDACClientSimulation::ResetAndDispatch() {
    panorama::IUIEngine* pEngine = panorama::UIEngine();
    m_nState = 0;
    pEngine->DispatchEventAsync(0.0f, DACClientSimEvent_10a8fa8::MakeEvent(nullptr));
}

// src: cls CDACPortraitWorldSystem (client.dll:0x1f3b50, 143 B)
void CDACPortraitWorldSystem::OnFlagEvent(const uint8_t* pFlagPayload) {
    panorama::IUIEngine* pEngine = panorama::UIEngine();
    if (pEngine && pFlagPayload[4] != 0)
        pEngine->DispatchEvent(DACPortraitEvent_10a9450::MakeEvent(nullptr));
}

// src: guess - dispatches default item equip event (client.dll:0x1b2220, 147 B)
bool DispatchDefaultItemEquip() {
    item_definition_index_t def;
    def.m_nValue = 0xffdc;
    panorama::UIEngine()->DispatchEvent(DACItemEquipEvent::MakeEvent(nullptr, def, true));
    return true;
}

class CPanoramaPanelOps {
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
    virtual void AddClass(const char* pszClass);                       // +0x460 (slot 140)
    virtual void v141(); virtual void v142(); virtual void v143(); virtual void v144();
    virtual void v145(); virtual void v146(); virtual void v147(); virtual void v148();
    virtual void v149(); virtual void v150(); virtual void v151(); virtual void v152();
    virtual void v153();
    virtual void SwitchClass(const char* pszClass);                    // +0x4d0 (slot 154)
    virtual void v155();
    virtual void SetHasClass(const char* pszClass, bool bHasClass);    // +0x4e0 (slot 156)
};

struct CPanoramaPanelHolder {
    void* m_pVtbl;
    CPanoramaPanelOps* m_pPanel; // +0x08
};

// src: str "TabPageUnderlord" (client.dll:0x15d140, 154 B)
bool OnTabPageUnderlord(CPanoramaPanelHolder* pHolder) {
    pHolder->m_pPanel->SwitchClass("TabPageUnderlord");
    panorama::UIEngine()->DispatchEvent(DACUnderlordTabEvent::MakeEvent(nullptr));
    return true;
}

extern void FinishDispatch_0aa720(void* pSelf); // src: client.dll:0x0aa720

// src: guess - dispatches async event with 1/60s delay then tail-calls helper (client.dll:0x0aa680, 156 B)
void DispatchAndFinish_0aa680(void* pSelf) {
    panorama::UIEngine()->DispatchEventAsync(1.0f / 60.0f, DACEvent_10a8624::MakeEvent(nullptr));
    FinishDispatch_0aa720(pSelf);
}

// src: str "ShowIntro" (client.dll:0x1d9570, 166 B)
bool OnShowIntro(CPanoramaPanelHolder* pHolder) {
    panorama::UIEngine()->DispatchEvent(DACShowIntroEvent::MakeEvent(nullptr));
    pHolder->m_pPanel->AddClass("ShowIntro");
    return true;
}

// src: str "ShowSocialPanel" (client.dll:0x0cafd0, 169 B)
bool OnShowSocialPanel(CPanoramaPanelHolder* pHolder) {
    panorama::UIEngine()->DispatchEvent(DACShowSocialPanelEvent::MakeEvent(nullptr));
    pHolder->m_pPanel->SetHasClass("ShowSocialPanel", true);
    return true;
}

struct CConCmdArgs {
    int32_t m_nArgc;
    int32_t m_nArgv0Size;
    char m_pArgSBuffer[512];
    char m_pArgvBuffer[512];
    const char* m_ppArgv[64];
    const char* Arg(int32_t i) const { return (i < 0 || i >= m_nArgc) ? "" : m_ppArgv[i]; }
};

// src: guess - concommand dispatching float event (client.dll:0x1eb1e0, 181 B)
void Cmd_DispatchFloatEvent(const void* pCtx, const CConCmdArgs& args) {
    float flVal = 4.0f;
    if (args.m_nArgc >= 2)
        flVal = static_cast<float>(V_atof(args.m_ppArgv[1]));
    panorama::UIEngine()->DispatchEventAsync(0.0f, DACEvent_10a9364_Float::MakeEvent(nullptr, flVal));
}

struct CMsgPlayerSelectedTalent {
    void* m_pVtbl;
    uint64_t m_nMeta;
    uint64_t m_nCachedSize;
    PlayerSlot_t m_PlayerSlot;          // +0x18
    item_definition_index_t m_ItemDef;  // +0x1c
    uint32_t m_nHeroID;                 // +0x20
};

// src: cls CGameMsg_k_EMsgPlayerSelectedTalent (client.dll:0x6c1630, 183 B)
void CGameMsg_k_EMsgPlayerSelectedTalent_Dispatch(void* pSelf, const CMsgPlayerSelectedTalent* pMsg) {
    panorama::UIEngine()->DispatchEventAsync(
        0.0f, DACPlayerSelectedTalent::MakeEvent(nullptr, pMsg->m_nHeroID, pMsg->m_PlayerSlot, pMsg->m_ItemDef));
}

// src: str "UL_UI.MainMenu_LoadoutActivate" (client.dll:0x0ec6f0, 196 B)
void DispatchLoadoutActivate_0ec6f0() {
    panorama::UIEngine()->DispatchEvent(DACLoadoutEvent_10a8710::MakeEvent(nullptr));
    panorama::UIEngine()->UISoundSystem()->PlaySoundEffect("UL_UI.MainMenu_LoadoutActivate", 2, 1.0f, 0.5f, 1.0f);
}

// src: str "UL_UI.MainMenu_LoadoutActivate" (client.dll:0x0ec7e0, 196 B)
void DispatchLoadoutActivate_0ec7e0() {
    panorama::UIEngine()->DispatchEvent(DACLoadoutEvent_10a8f94::MakeEvent(nullptr));
    panorama::UIEngine()->UISoundSystem()->PlaySoundEffect("UL_UI.MainMenu_LoadoutActivate", 2, 1.0f, 0.5f, 1.0f);
}

struct CMsgTeammateDuosMessage {
    void* m_pVtbl;
    uint64_t m_nMeta;
    uint64_t m_nCachedSize;
    uint32_t m_nArg0;               // +0x18
    EDuosMessageType m_eType;       // +0x1c
    EDuosMessageTargetType m_eTarget; // +0x20
    uint32_t m_nArg3;               // +0x24
};

// src: cls CGameMsg_k_EMsgServerToClientTeammateDuosMessage (client.dll:0x6c1a30, 202 B)
void CGameMsg_k_EMsgServerToClientTeammateDuosMessage_Dispatch(void* pSelf, const CMsgTeammateDuosMessage* pMsg) {
    panorama::UIEngine()->DispatchEventAsync(
        0.0f, DACTeammateDuosMessage::MakeEvent(nullptr, pMsg->m_nArg0, pMsg->m_eType, pMsg->m_eTarget, pMsg->m_nArg3));
}

struct CMsgItemChangedOwner {
    void* m_pVtbl;
    uint64_t m_nMeta;
    uint64_t m_nCachedSize;
    uint32_t m_nOldOwner; // +0x18
    uint32_t m_nNewOwner; // +0x1c
    uint32_t m_nSlot;     // +0x20
    uint32_t m_nItemID;   // +0x24
};

// src: cls CGameMsg_k_EMsgItemChangedOwner (client.dll:0x6c13e0, 204 B)
void CGameMsg_k_EMsgItemChangedOwner_Dispatch(void* pSelf, const CMsgItemChangedOwner* pMsg) {
    panorama::UIEngine()->DispatchEventAsync(
        0.0f, DACItemChangedOwner::MakeEvent(
            nullptr, pMsg->m_nItemID,
            PlayerSlot_t(static_cast<uint8_t>(pMsg->m_nOldOwner)),
            PlayerSlot_t(static_cast<uint8_t>(pMsg->m_nNewOwner)),
            pMsg->m_nSlot));
}

struct CMsgPlayerEliminated {
    void* m_pVtbl;
    uint64_t m_nMeta;
    uint64_t m_nCachedSize;
    uint32_t m_nPlayerSlot;  // +0x18
    uint32_t m_nPlacement;   // +0x1c
    uint32_t m_nMatchID;     // +0x20
    uint32_t m_nKillerSlot;  // +0x24
    bool m_bDisconnected;    // +0x28
};

// src: cls CGameMsg_k_EMsgPlayerEliminated (client.dll:0x6c1750, 209 B)
void CGameMsg_k_EMsgPlayerEliminated_Dispatch(void* pSelf, const CMsgPlayerEliminated* pMsg) {
    panorama::UIEngine()->DispatchEventAsync(
        0.0f, DACPlayerEliminated::MakeEvent(
            nullptr, pMsg->m_nMatchID,
            PlayerSlot_t(static_cast<uint8_t>(pMsg->m_nPlayerSlot)),
            pMsg->m_nPlacement,
            PlayerSlot_t(static_cast<uint8_t>(pMsg->m_nKillerSlot)),
            pMsg->m_bDisconnected));
}

struct CMsgPlayerCombinedHero {
    void* m_pVtbl;
    uint64_t m_nMeta;
    uint64_t m_nCachedSize;
    PlayerSlot_t m_PlayerSlot; // +0x18
    uint32_t m_nHeroID;        // +0x1c
    uint32_t m_nRank;          // +0x20
    uint32_t m_nEntIndex;      // +0x24
    uint32_t m_nMatchID;       // +0x28
    bool m_bFromBench;         // +0x2c
};

// src: cls CGameMsg_k_EMsgPlayerCombinedHero (client.dll:0x6c0f70, 228 B)
void CGameMsg_k_EMsgPlayerCombinedHero_Dispatch(void* pSelf, const CMsgPlayerCombinedHero* pMsg) {
    panorama::UIEngine()->DispatchEventAsync(
        0.0f, DACPlayerCombinedHero::MakeEvent(
            nullptr, pMsg->m_nMatchID, pMsg->m_PlayerSlot, pMsg->m_nHeroID, pMsg->m_nRank, pMsg->m_nEntIndex, pMsg->m_bFromBench));
}

struct CCombatSimGlobals {
    uint8_t m_Lead[0x1c];
    float m_flTickInterval; // +0x1c
};
extern CCombatSimGlobals* g_pCombatGlobals; // src: client.dll:0x105fa28

class CCombatEntity {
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
    virtual void v124(); virtual void v125();
    virtual void OnCombatStateUpdated(); // +0x3f0 (slot 126)

    uint8_t m_EntityBase[0x890];
    int32_t m_nCombatUnitID; // +0x898
    uint8_t m_CombatFields[0xcc];
    int32_t m_nTimerReset;   // +0x968
    uint8_t m_CombatTimers[0x8c];
    int32_t m_nState;        // +0x9f8
};

struct CCombatEventMsg {
    void* m_pVtbl;
    CCombatEntity* m_pEntity; // +0x08
    uint32_t m_nFlags;        // +0x10
    uint32_t m_nRound;        // +0x14
    uint32_t m_nSequence;     // +0x18
    uint32_t m_nEventType;    // +0x1c
    float m_flStartTime;      // +0x20
    float m_flElapsed;        // +0x24
};

// src: cls CDACCS_Combat (client.dll:0x67c1d0, 236 B)
void CDACCS_Combat_OnEvent(void* pSelf, CCombatEventMsg* pMsg) {
    CCombatEntity* pEnt = pMsg->m_pEntity;
    if (!pEnt)
        return;
    if (pMsg->m_flElapsed > (g_pCombatGlobals->m_flTickInterval + g_pCombatGlobals->m_flTickInterval)) {
        pEnt->OnCombatStateUpdated();
        if (pEnt->m_nState == 10) {
            pEnt->m_nTimerReset = 0;
            pEnt->OnCombatStateUpdated();
        }
    }
    panorama::UIEngine()->DispatchEvent(DACCombatStateEvent_Int::MakeEvent(nullptr, pMsg->m_pEntity->m_nCombatUnitID));
}

// src: guess - dispatches pair of zero-arg events (client.dll:0x23ab70, 254 B)
void DispatchPairEvents_23ab70() {
    panorama::UIEngine()->DispatchEvent(DACEvent_10a968c::MakeEvent(nullptr));
    panorama::UIEngine()->DispatchEvent(DACEvent_10a9688::MakeEvent(nullptr));
}

struct CBattlePassEquipItem {
    uint8_t m_Lead[0x20];
    item_definition_index_t m_ItemDef; // +0x20
};

struct CBattlePassEquipHolder {
    void* m_pVtbl;
    CBattlePassEquipItem* m_pItem;   // +0x08
    EDACGlobalLoadoutSlot m_eSlot;   // +0x10
    DACEquipSubSlot_t m_SubSlot;     // +0x14
};

// src: str "UL_UI.BattlePass_EquipActivate" (client.dll:0x200bb0, 255 B)
void OnBattlePassEquipActivate(CBattlePassEquipHolder* pHolder) {
    panorama::UIEngine()->UISoundSystem()->PlaySoundEffect("UL_UI.BattlePass_EquipActivate", 2, 1.0f, 0.5f, 1.0f);
    panorama::UIEngine()->DispatchEvent(
        DACBattlePassEquipEvent::MakeEvent(nullptr, pHolder->m_pItem->m_ItemDef, pHolder->m_eSlot, pHolder->m_SubSlot));
}

// src: guess - dispatches targeted int event with -1 (client.dll:0x1553c0, 259 B)
bool DispatchPanelSelectInvalid(panorama::IUIPanelClient* pPanelClient) {
    panorama::UIEngine()->DispatchEventAsync(0.0f, DACPanelSelectEvent_Int::MakeEvent(pPanelClient, -1));
    return true;
}
