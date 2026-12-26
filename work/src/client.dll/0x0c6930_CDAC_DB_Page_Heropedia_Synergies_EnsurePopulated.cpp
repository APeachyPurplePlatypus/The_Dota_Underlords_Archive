// src: str "SynergySnippet", "#DAC_Synergy_%s", "synergy_name", "SynergyIcon" (client.dll:0xc6930)
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "source2/client_ui_popup_heropedia.h"
#include "include/p5_dac_ui_panels.h"
#include "source2/dac_definitions.h"
#include "source2/dac_game_manager.h"
#include "source2/panorama_event.h"
#include "source2/tier1/fmtstr.h"

extern "C" __declspec(dllimport) void Msg(const char*, ...);

// A CPanel2D method in the shipped code: sets the event of "onactivate". guess: name
void SetActivateEvent(panorama::CPanel2D* pPanel, panorama::IUIEvent* pEvent); // src: client.dll:0xafecc0

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class DACShowHeropediaSynergyPopup {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10a91bc

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, int nKeyword) {
        return new panorama::CUIEvent1<int>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, nKeyword);
    }
};

// guess: name. The same code as in the property handlers of the synergy icons (client.dll:0x21acb0, 0x21bea0).
static inline void SetIconKeyword(CDAC_UI_Synergy_Icon_NoBars* pIcon, EUnitKeyword eKeyword) {
    const DAC_SynergyData_t* pSynergy = g_pDACGameManager->FindSynergyDefinition(eKeyword);
    if (pSynergy)
        pIcon->SwitchClass("keywordname", pSynergy->m_strKeywordName.Get());
    else
        Msg("WARNING: synergy icon with invalid keyword param %d\n", eKeyword);

    if (eKeyword != pIcon->m_eKeyword) {
        pIcon->SwitchClass("Style", CFmtStr("Style%d", eKeyword % 16 + 1));
        pIcon->m_eKeyword = eKeyword;
    }
}

// guess: function and name. The shipped code keeps the buffer of the name alive until the icon is set up (the buffer of the
// style name does not reuse it), so the name is the argument of one inlined function that does both.
static inline CDAC_UI_Synergy_Icon_NoBars* SetSynergyNameAndIcon(panorama::CPanel2D* pPanel, const char* pszName, const DAC_SynergyData_t* pSynergy) {
    pPanel->SetDialogVariableLocString("synergy_name", pszName);
    panorama::IUIPanel* pIconPanel = pPanel->m_pPanel->FindChildInLayoutFileRequired("SynergyIcon");
    CDAC_UI_Synergy_Icon_NoBars* pIcon = pIconPanel ? static_cast<CDAC_UI_Synergy_Icon_NoBars*>(pIconPanel->ClientPtr()) : nullptr;
    if (pIcon)
        SetIconKeyword(pIcon, static_cast<EUnitKeyword>(pSynergy->m_nSynergyID));
    return pIcon;
}

// client.dll:0xc6930
void CDAC_DB_Page_Heropedia_Synergies::EnsurePopulated() {
    if (m_bPopulated)
        return;
    m_bPopulated = true;

    m_pSynergyList->m_pPanel->RemoveAndDeleteChildren();
    for (int nKeyword : CDAC_DB_Page_Heropedia_Heroes::GetHeroSortList()->m_vecSynergies) {
        const DAC_SynergyData_t* pSynergy = g_pDACGameManager->FindSynergyDefinition(nKeyword);
        if (!pSynergy)
            continue;
        panorama::CPanel2D* pPanel = ::new panorama::CPanel2D(m_pSynergyList, nullptr);
        pPanel->m_pPanel->LoadLayoutSnippet("SynergySnippet");
        CDAC_UI_Synergy_Icon_NoBars* pIcon =
            SetSynergyNameAndIcon(pPanel, CFmtStr("#DAC_Synergy_%s", pSynergy->m_strKeywordName.Get()), pSynergy);
        if (pIcon) {
            SetActivateEvent(pIcon, DACShowHeropediaSynergyPopup::MakeEvent(this, pSynergy->m_nSynergyID));
        }
        SetActivateEvent(pPanel, DACShowHeropediaSynergyPopup::MakeEvent(this, pSynergy->m_nSynergyID));
    }
}
