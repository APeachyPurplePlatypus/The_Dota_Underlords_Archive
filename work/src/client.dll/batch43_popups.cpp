// src: client.dll batch 43 (gem-w4 r28) - 4 matched popup / root handlers (+699 B)
// Canonical game recipe: --profile valve --toolset 14.29.30148 -- /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include

#include <stddef.h>
#include <stdint.h>
#include <string.h>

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
    void ShiftElementsLeft(int32_t elem, int32_t num = 1) {
        int32_t nMove = m_Size - elem - num;
        if (nMove > 0) {
            memmove(&m_pMemory[elem], &m_pMemory[elem + num], static_cast<size_t>(nMove) * sizeof(PopupHostEntry_t));
        }
    }
    void FindAndRemoveHost(void* pHost) {
        for (int32_t i = 0; i < m_Size; ++i) {
            if (m_pMemory[i].m_pHost == pHost) {
                ShiftElementsLeft(i, 1);
                --m_Size;
                return;
            }
        }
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

// forceinline: reverse scan of g_vecPopupHosts is inlined in client.dll:0x663880
static __forceinline CUI_PopupManager* FindActivePopupManager() {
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

extern CUI_PopupManager* GetActivePopupManager_1c34e0(); // src: client.dll:0x1c34e0
extern void ShowGenericPopup_942360(CUI_PopupManager* pManager, const char* pszTitle, const char* pszBody, const char* pszUnused, bool bFlag); // src: client.dll:0x942360
extern void ShowPopup_941da0(CUI_PopupManager* pManager, CUI_Popup* pPopup); // src: client.dll:0x941da0

extern const bool g_bGenericPopupFlag_ecfba6; // src: client.dll:0xecfba6

// --- 0x663880 (238 B) ---
// src: guess - shows #DAC_Reconnect_IncompatibleVersion popup (client.dll:0x663880)
bool ShowReconnectIncompatibleVersion_663880() {
    ShowGenericPopup_942360(
        FindActivePopupManager(),
        "#DAC_Reconnect_IncompatibleVersionTitle",
        "#DAC_Reconnect_IncompatibleVersionBody",
        nullptr,
        g_bGenericPopupFlag_ecfba6);
    return true;
}

// --- 0x943aa0 (217 B) ---
// src: guess - listener registry exposing RemoveListener at slot 5 (+0x28)
class IListenerRegistry_118d6a0 {
public:
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void RemoveListener(void* pListener) = 0; // slot 5 (+0x28)
};
extern IListenerRegistry_118d6a0* g_pListenerRegistry_118d6a0; // src: client.dll:0x118d6a0

// src: RTTI .?AVIGameEventListener2@@ (client.dll:0xd12d50)
class IGameEventListener2 {
public:
    virtual ~IGameEventListener2() {}
};

// src: RTTI .?AVCGameEventListener@@ (client.dll:0xd12d68)
class CGameEventListener : public IGameEventListener2 {
public:
    bool m_bRegistered; // +0x08 (object +0x28)

    virtual ~CGameEventListener() {
        if (m_bRegistered) {
            if (g_pListenerRegistry_118d6a0) {
                g_pListenerRegistry_118d6a0->RemoveListener(this);
            }
            m_bRegistered = false;
        }
    }
};

// src: RTTI .?AVCUI_Root@@ (client.dll:0xebbbc0 / 0xebbe40, dtor 0x943aa0, 217 B)
class CUI_Root : public panorama::CPanel2D, public CGameEventListener {
public:
    virtual ~CUI_Root();
};
static_assert(sizeof(panorama::CPanel2D) == 0x20, "CPanel2D size");

CUI_Root::~CUI_Root() {
    g_vecPopupHosts.FindAndRemoveHost(this);
}

// --- 0x095570 (122 B) ---
// src: RTTI .?AVCDAC_UI_Popup_RewardsAbout@@ (client.dll:0x095570, vtable 0xd43a30)
class CDAC_UI_Popup_RewardsAbout : public CUI_Popup {
public:
    // forceinline: single-use popup ctor is inlined into client.dll:0x095570
    __forceinline CDAC_UI_Popup_RewardsAbout(CUI_PopupManager* pParent)
        : CUI_Popup(reinterpret_cast<panorama::CPanel2D*>(pParent), "RewardsAboutPopup", nullptr) {
        m_pPanel->LoadLayout("file://{resources}/layout/popups/popup_rewards_about.xml", false, false);
    }
};
static_assert(sizeof(CDAC_UI_Popup_RewardsAbout) == 0x58, "CDAC_UI_Popup_RewardsAbout size");

// src: guess - opens RewardsAboutPopup (client.dll:0x095570)
bool OpenRewardsAboutPopup_095570() {
    CDAC_UI_Popup_RewardsAbout* pPopup = new CDAC_UI_Popup_RewardsAbout(GetActivePopupManager_1c34e0());
    ShowPopup_941da0(GetActivePopupManager_1c34e0(), pPopup);
    return true;
}

// --- 0x181240 (122 B) ---
// src: RTTI .?AVCDAC_UI_Popup_CityCrawl_Challenges@@ (client.dll:0x181240, vtable 0xd0e2b8)
class CDAC_UI_Popup_CityCrawl_Challenges : public CUI_Popup {
public:
    // forceinline: single-use popup ctor is inlined into client.dll:0x181240
    __forceinline CDAC_UI_Popup_CityCrawl_Challenges(CUI_PopupManager* pParent)
        : CUI_Popup(reinterpret_cast<panorama::CPanel2D*>(pParent), "CityCrawlChallengesPopup", nullptr) {
        m_pPanel->LoadLayout("file://{resources}/layout/popups/popup_citycrawl_challenges.xml", false, false);
    }
};
static_assert(sizeof(CDAC_UI_Popup_CityCrawl_Challenges) == 0x58, "CDAC_UI_Popup_CityCrawl_Challenges size");

// src: guess - opens CityCrawlChallengesPopup (client.dll:0x181240)
bool OpenCityCrawlChallengesPopup_181240() {
    CDAC_UI_Popup_CityCrawl_Challenges* pPopup = new CDAC_UI_Popup_CityCrawl_Challenges(GetActivePopupManager_1c34e0());
    ShowPopup_941da0(GetActivePopupManager_1c34e0(), pPopup);
    return true;
}
