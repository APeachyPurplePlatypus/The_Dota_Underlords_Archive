// src: client.dll batch 38 (gem-w4 r24) - 0x0af2a0 (584 B)
// Canonical game recipe: --profile valve --toolset 14.29.30148 -- /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include

#include <stddef.h>
#include <stdint.h>

#define PANORAMA_GAME_INLINE_NEW
#include "source2/panorama_event.h"
#include "source2/panorama/panel2d.h"
#include "source2/client_ui_popup.h"

class CUI_PopupManager;

extern CUIEventType g_EventType_DACPopupCityCrawlDoPrestige; // src: str "DACPopupCityCrawlDoPrestige" (client.dll:0x10a9094)

static inline panorama::CPanoramaSymbol EventTypeToSym_0af2a0(CUIEventType t) {
    panorama::CPanoramaSymbol s;
    s.m_nId = t.m_nValue;
    return s;
}

// src: guess - panel hosting a popup manager registered in g_vecPopupHosts (client.dll:0x11612c8)
class CPopupHostPanel : public panorama::CPanel2D {
public:
    uint64_t m_nField20;               // +0x20
    uint64_t m_nField28;               // +0x28
    uint64_t m_nField30;               // +0x30
    CUI_PopupManager* m_pPopupManager; // +0x38
};

struct PopupHostEntry_t {
    uint64_t m_nFlags;        // +0x00
    CPopupHostPanel* m_pHost; // +0x08
};
static_assert(sizeof(PopupHostEntry_t) == 0x10, "PopupHostEntry_t size");

struct PopupHostVec_t {
    int32_t m_Size;
    int32_t m_nReserved;
    PopupHostEntry_t* m_pMemory;

    int32_t Count() const { return m_Size; }
    CPopupHostPanel* GetHost(int32_t i) const {
        return (i < m_Size) ? m_pMemory[i].m_pHost : nullptr;
    }
};

extern PopupHostVec_t g_vecPopupHosts; // src: client.dll:0x11612c8

// src: guess - IUIWindow subset exposing slot 57 (+0x1c8) visibility check
class CPopupHostWindow {
public:
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Slot6() = 0;
    virtual void Slot7() = 0;
    virtual void Slot8() = 0;
    virtual void Slot9() = 0;
    virtual void Slot10() = 0;
    virtual void Slot11() = 0;
    virtual void Slot12() = 0;
    virtual void Slot13() = 0;
    virtual void Slot14() = 0;
    virtual void Slot15() = 0;
    virtual void Slot16() = 0;
    virtual void Slot17() = 0;
    virtual void Slot18() = 0;
    virtual void Slot19() = 0;
    virtual void Slot20() = 0;
    virtual void Slot21() = 0;
    virtual void Slot22() = 0;
    virtual void Slot23() = 0;
    virtual void Slot24() = 0;
    virtual void Slot25() = 0;
    virtual void Slot26() = 0;
    virtual void Slot27() = 0;
    virtual void Slot28() = 0;
    virtual void Slot29() = 0;
    virtual void Slot30() = 0;
    virtual void Slot31() = 0;
    virtual void Slot32() = 0;
    virtual void Slot33() = 0;
    virtual void Slot34() = 0;
    virtual void Slot35() = 0;
    virtual void Slot36() = 0;
    virtual void Slot37() = 0;
    virtual void Slot38() = 0;
    virtual void Slot39() = 0;
    virtual void Slot40() = 0;
    virtual void Slot41() = 0;
    virtual void Slot42() = 0;
    virtual void Slot43() = 0;
    virtual void Slot44() = 0;
    virtual void Slot45() = 0;
    virtual void Slot46() = 0;
    virtual void Slot47() = 0;
    virtual void Slot48() = 0;
    virtual void Slot49() = 0;
    virtual void Slot50() = 0;
    virtual void Slot51() = 0;
    virtual void Slot52() = 0;
    virtual void Slot53() = 0;
    virtual void Slot54() = 0;
    virtual void Slot55() = 0;
    virtual void Slot56() = 0;
    virtual bool IsVisible() = 0; // slot 57 (+0x1c8)
};

// forceinline: reverse scan of g_vecPopupHosts is inlined at both call sites in client.dll:0x0af2a0
static __forceinline CUI_PopupManager* FindActivePopupManager_0af2a0() {
    for (int32_t i = g_vecPopupHosts.Count() - 1; i >= 0; --i) {
        CPopupHostPanel* pHost = g_vecPopupHosts.GetHost(i);
        CPopupHostWindow* pWin = reinterpret_cast<CPopupHostWindow*>(pHost->m_pPanel->GetParentWindow());
        if (pWin->IsVisible()) {
            panorama::CPanel2D* pParent = pHost->GetParentClient();
            if (!pParent->m_pPanel->HasClass("RootHidden")) {
                if (pHost->m_pPopupManager) {
                    return pHost->m_pPopupManager;
                }
            }
        }
    }
    return nullptr;
}

extern void ShowPopup_941da0(CUI_PopupManager* pManager, CUI_Popup* pPopup); // src: client.dll:0x941da0

// src: RTTI .?AVCDAC_UI_Popup_CityCrawl_Prestige@@ (client.dll:0xd33b70, 0x0af2a0, 584 B)
class CDAC_UI_Popup_CityCrawl_Prestige : public CUI_Popup {
public:
    uint32_t m_nPrestigeState; // +0x58
    uint16_t m_unItemID;       // +0x5c

    CDAC_UI_Popup_CityCrawl_Prestige(CUI_PopupManager* pParent)
        : CUI_Popup(reinterpret_cast<panorama::CPanel2D*>(pParent), "PopupCityCrawlPrestige", nullptr),
          m_nPrestigeState(0),
          m_unItemID(0) {
        m_pPanel->LoadLayout("file://{resources}/layout/popups/dac_ui_popup_citycrawl_prestige.xml", false, false);
        if (g_pUIEngine) {
            g_pUIEngine->RegisterEventHandler(
                EventTypeToSym_0af2a0(g_EventType_DACPopupCityCrawlDoPrestige),
                this,
                panorama::UtlMakeDelegate(this, &CDAC_UI_Popup_CityCrawl_Prestige::OnDoPrestige));
        }
    }

    bool OnDoPrestige(); // src: client.dll:0x1b3550
};
static_assert(sizeof(CDAC_UI_Popup_CityCrawl_Prestige) == 0x60, "CDAC_UI_Popup_CityCrawl_Prestige size");

// src: guess - panel hosting Prestige popup command handler (client.dll:0x0af2a0)
class CCityCrawlPrestigeOwner_0af2a0 {
public:
    bool OnShowCityCrawlPrestigePopup_0af2a0();
};

bool CCityCrawlPrestigeOwner_0af2a0::OnShowCityCrawlPrestigePopup_0af2a0() {
    CDAC_UI_Popup_CityCrawl_Prestige* pPopup =
        new CDAC_UI_Popup_CityCrawl_Prestige(FindActivePopupManager_0af2a0());
    pPopup->m_nPrestigeState = 2;
    pPopup->m_unItemID = 0x318a;
    ShowPopup_941da0(FindActivePopupManager_0af2a0(), pPopup);
    return true;
}
