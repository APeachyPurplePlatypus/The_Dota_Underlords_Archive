// src: client.dll batch 26 (gem-w4 r15) - Panorama CUIEvent0/1 dispatchers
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

#define DAC_DECLARE_EVENT1(name, T0)                                                                \
    class name {                                                                                    \
    public:                                                                                         \
        static CUIEventType s_EventType;                                                            \
        static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, T0 a0)              \
        {                                                                                           \
            return new panorama::CUIEvent1<T0>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, a0); \
        }                                                                                           \
    }

DAC_DECLARE_EVENT0(DACEvent_10a8654);                // src: client.dll:0x10a8654
DAC_DECLARE_EVENT0(DACEvent_10a8f88);                // src: client.dll:0x10a8f88
DAC_DECLARE_EVENT1(DACEvent_10a885c, int32_t);       // src: client.dll:0x10a885c
DAC_DECLARE_EVENT1(DACEvent_10aec9c, uint32_t);      // src: client.dll:0x10aec9c

class CPanoramaPanelOps26 {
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
    virtual void AddClass(const char* pszClass);                                // +0x460 (slot 140)
    virtual void v141(); virtual void v142(); virtual void v143(); virtual void v144();
    virtual void v145(); virtual void v146(); virtual void v147(); virtual void v148();
    virtual void v149(); virtual void v150(); virtual void v151(); virtual void v152();
    virtual void v153(); virtual void v154(); virtual void v155();
    virtual void SetHasClass(const char* pszClass, bool bHasClass);             // +0x4e0 (slot 156)
    virtual void v157(); virtual void v158(); virtual void v159();
    virtual void SetDialogVariable(const char* pszKey, const char* pszValue);   // +0x500 (slot 160)
};

// --- 0x648540 (196 B) ---
extern uint8_t* GetStoreUI_0e5780();               // src: client.dll:0x0e5780
extern void RefreshStore_0e5d60(void* pObj);       // src: client.dll:0x0e5d60
extern uint32_t QueryStoreVal_645130(void* pSelf); // src: client.dll:0x645130

struct CStoreWatcher_648540 {
    uint8_t m_Lead[0x4e8];
    uint32_t m_nCachedValue; // +0x4e8
};

// src: guess - refreshes store UI and emits change event (client.dll:0x648540, 196 B)
void UpdateStoreValue_648540(CStoreWatcher_648540* pSelf) {
    uint32_t nValue = QueryStoreVal_645130(pSelf);
    if (nValue != pSelf->m_nCachedValue) {
        pSelf->m_nCachedValue = nValue;
        RefreshStore_0e5d60(GetStoreUI_0e5780() + 0xb0);
        panorama::UIEngine()->DispatchEventAsync(0.1f, DACEvent_10aec9c::MakeEvent(nullptr, nValue));
    }
}

// --- 0x0d4ee0 (253 B) ---
extern uint8_t g_ModeTarget_1146340;                             // src: client.dll:0x1146340
extern void SetModeSetting_bfad70(void* pTarget, int32_t nMode); // src: client.dll:0xbfad70
extern void RefreshModeUI_0d3750(void* pSelf);                   // src: client.dll:0x0d3750

struct CModeSelector_0d4ee0 {
    void* m_pVtbl;
    CPanoramaPanelOps26* m_pPanel; // +0x08
};

// src: str "SelectedMode" (client.dll:0x0d4ee0, 253 B)
bool SelectGameMode_0d4ee0(CModeSelector_0d4ee0* pSelf, int32_t nMode) {
    switch (nMode) {
    case 0:
        pSelf->m_pPanel->SetDialogVariable("SelectedMode", "SelectedModeTurbo");
        break;
    case 1:
        pSelf->m_pPanel->SetDialogVariable("SelectedMode", "SelectedModeStandard");
        break;
    case 2:
        pSelf->m_pPanel->SetDialogVariable("SelectedMode", "SelectedModeDuos");
        break;
    case 3:
        pSelf->m_pPanel->SetDialogVariable("SelectedMode", "SelectedModeTraining");
        break;
    default:
        break;
    }
    SetModeSetting_bfad70(&g_ModeTarget_1146340, nMode);
    RefreshModeUI_0d3750(pSelf);
    panorama::UIEngine()->DispatchEvent(DACEvent_10a885c::MakeEvent(nullptr, nMode));
    return true;
}

// --- 0x1cc950 (325 B) ---
extern void* g_pStateObj_1131b80;                        // src: client.dll:0x1131b80
extern panorama::IUIEvent* MakeEvent_148700(void* pObj); // src: client.dll:0x148700

// src: str "ShowVictory" (client.dll:0x1cc950, 325 B)
bool OnShowVictoryEx_1cc950(CModeSelector_0d4ee0* pSelf) {
    pSelf->m_pPanel->AddClass("ShowVictory");
    panorama::UIEngine()->DispatchEvent(MakeEvent_148700(g_pStateObj_1131b80));
    panorama::UIEngine()->DispatchEventAsync(0.1f, DACEvent_10a8f88::MakeEvent(nullptr));
    panorama::UIEngine()->DispatchEventAsync(1.0f, DACEvent_10a8654::MakeEvent(nullptr));
    return true;
}
