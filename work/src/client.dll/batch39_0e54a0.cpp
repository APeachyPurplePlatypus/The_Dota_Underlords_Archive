// src: client.dll batch 39 (gem-w4 r25) - 0x0e54a0 (475 B)
// Canonical game recipe: --profile valve --toolset 14.29.30148 -- /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include

#include <stddef.h>
#include <stdint.h>

#define PANORAMA_GAME_INLINE_NEW
#include "source2/panorama_event.h"
#include "source2/panorama/panel2d.h"
#include "source2/client_ui_popup.h"

class CUI_PopupManager;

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

// forceinline: reverse scan of g_vecPopupHosts is inlined at both call sites in client.dll:0x0e54a0
static __forceinline CUI_PopupManager* FindActivePopupManager_0e54a0() {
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

class CMoviePanel;
extern void MoviePanel_SetMovie_b5c610(CMoviePanel* pMovie, const char* pszMovie, const char* pszUnused); // src: client.dll:0xb5c610
extern void MoviePanel_Play_b5bf60(CMoviePanel* pMovie, int nPlay, int nUnused); // src: client.dll:0xb5bf60
extern void ShowPopup_941da0(CUI_PopupManager* pManager, CUI_Popup* pPopup); // src: client.dll:0x941da0

// src: RTTI .?AVCDAC_UI_Popup_Movie@@ (client.dll:0xd3abc0, ctor 0x1c8f90)
class CDAC_UI_Popup_Movie : public CUI_Popup {
public:
    CMoviePanel* m_pMoviePanel; // +0x58
    uint64_t m_nField60;        // +0x60
    uint64_t m_nField68;        // +0x68

    CDAC_UI_Popup_Movie(CUI_PopupManager* pParent); // src: client.dll:0x1c8f90
};
static_assert(sizeof(CDAC_UI_Popup_Movie) == 0x70, "CDAC_UI_Popup_Movie size");

// src: guess - popup command handler creating and playing intro movie popup (client.dll:0x0e54a0)
bool OnShowIntroMoviePopup_0e54a0() {
    CDAC_UI_Popup_Movie* pPopup =
        new CDAC_UI_Popup_Movie(FindActivePopupManager_0e54a0());
    MoviePanel_SetMovie_b5c610(pPopup->m_pMoviePanel, "file://{resources}/videos/intro_movie.webm", nullptr);
    MoviePanel_Play_b5bf60(pPopup->m_pMoviePanel, true, false);
    ShowPopup_941da0(FindActivePopupManager_0e54a0(), pPopup);
    return true;
}
