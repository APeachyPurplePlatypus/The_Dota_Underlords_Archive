// src: client.dll batch 41 (gem-w4 r27) - 10 small FindActivePopupManager() handlers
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

// forceinline: reverse scan of g_vecPopupHosts is inlined in all popup handlers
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

extern void ShowGenericPopup_942360(CUI_PopupManager* pManager, const char* pszTitle, const char* pszBody, const char* pszUnused, bool bFlag); // src: client.dll:0x942360
extern void ShowPopup_941da0(CUI_PopupManager* pManager, CUI_Popup* pPopup); // src: client.dll:0x941da0

extern const bool g_bGenericPopupFlag_ecfb90; // src: client.dll:0xecfb90
extern const bool g_bGenericPopupFlag_ecfb91; // src: client.dll:0xecfb91
extern const bool g_bGenericPopupFlag_ecfb92; // src: client.dll:0xecfb92
extern const bool g_bGenericPopupFlag_ecfb93; // src: client.dll:0xecfb93
extern const bool g_bGenericPopupFlag_ecfb94; // src: client.dll:0xecfb94
extern const bool g_bGenericPopupFlag_ecfb95; // src: client.dll:0xecfb95

// --- 0x0f6b90 (286 B) ---
class CDACGCClient_0f8230;
extern CDACGCClient_0f8230* GetDACGCClient_0f8230(); // src: client.dll:0x0f8230
extern void ClearMatchmakingState_0f83b0(CDACGCClient_0f8230* pClient); // src: client.dll:0x0f83b0

struct MatchmakingStoppedMsg_t {
    void* m_pVTable;        // +0x00
    void* m_pUnknownFields; // +0x08
    uint32_t m_nHasBits;    // +0x10
    uint32_t m_nCachedSize; // +0x14
    int32_t m_nReason;      // +0x18
};

// src: RTTI CInlineJob_CMsgGCToClientMatchmakingStopped (client.dll:0x0f6b90)
class CInlineJob_CMsgGCToClientMatchmakingStopped {
public:
    void OnMatchmakingStopped(void* pUnused, const MatchmakingStoppedMsg_t* pMsg) {
        ClearMatchmakingState_0f83b0(GetDACGCClient_0f8230());
        const char* pszReason;
        switch (pMsg->m_nReason) {
        case 1:
            pszReason = "#DAC_MatchmakingStopped_Reason_VersionUpdated";
            break;
        case 0:
        default:
            pszReason = "#DAC_MatchmakingStopped_Reason_Unspecified";
            break;
        }
        ShowGenericPopup_942360(
            FindActivePopupManager(),
            "#DAC_MatchmakingStopped_Header",
            pszReason,
            nullptr,
            g_bGenericPopupFlag_ecfb91);
    }
};

void MatchmakingStoppedEntry_0f6b90(CInlineJob_CMsgGCToClientMatchmakingStopped* pJob, void* pUnused, const MatchmakingStoppedMsg_t* pMsg) {
    pJob->OnMatchmakingStopped(pUnused, pMsg);
}

// --- 0x143e80 (274 B) ---
// src: guess - popup constructed by client.dll:0x1b44c0 with size 0x80
class CDAC_UI_Popup_1b44c0 : public CUI_Popup {
public:
    CDAC_UI_Popup_1b44c0(CUI_PopupManager* pManager); // src: client.dll:0x1b44c0
    uint64_t m_nExtra[5]; // +0x58..0x7f
};
static_assert(sizeof(CDAC_UI_Popup_1b44c0) == 0x80, "CDAC_UI_Popup_1b44c0 size");

// src: guess - opens popup 0x1b44c0 if an active popup manager exists (client.dll:0x143e80)
bool OpenPopup_143e80() {
    CUI_PopupManager* pMgr = FindActivePopupManager();
    if (pMgr == nullptr) {
        return true;
    }
    CDAC_UI_Popup_1b44c0* pPopup = new CDAC_UI_Popup_1b44c0(pMgr);
    ShowPopup_941da0(pMgr, pPopup);
    return true;
}

// --- 0x0f68c0 (269 B) ---
struct GameState_6be050 {
    uint64_t m_nFields[29]; // +0x00..0xe7
    int32_t m_nState;       // +0xe8
};
extern GameState_6be050* GetGameState_6be050(); // src: client.dll:0x6be050

// src: guess - shows #DAC_AlreadyInGame popup if game state is 3 (client.dll:0x0f68c0)
bool CheckAlreadyInGame_0f68c0() {
    GetDACGCClient_0f8230();
    if (GetGameState_6be050()->m_nState != 3) {
        return true;
    }
    ShowGenericPopup_942360(
        FindActivePopupManager(),
        nullptr,
        "#DAC_AlreadyInGame",
        nullptr,
        g_bGenericPopupFlag_ecfb91);
    return false;
}

// --- 0x1b6a60 (252 B) ---
// src: guess - party panel holding version mismatch body text at +0x140
class CPartyVersionPanel_1b6a60 {
public:
    uint64_t m_nFields[40];    // +0x000..0x13f
    const char* m_pszBodyText; // +0x140

    bool ShowVersionPopup_1b6a60();
};
static_assert(offsetof(CPartyVersionPanel_1b6a60, m_pszBodyText) == 0x140, "m_pszBodyText");

// src: guess - displays #DAC_PartyVersion_Title popup with body text (client.dll:0x1b6a60)
bool CPartyVersionPanel_1b6a60::ShowVersionPopup_1b6a60() {
    ShowGenericPopup_942360(
        FindActivePopupManager(),
        "#DAC_PartyVersion_Title",
        m_pszBodyText,
        nullptr,
        g_bGenericPopupFlag_ecfb93);
    return true;
}

// --- 0x0eb790 (238 B) ---
// src: guess - shows #DAC_LoadoutEquip_Failed popup (client.dll:0x0eb790)
bool ShowLoadoutEquipFailed_0eb790() {
    ShowGenericPopup_942360(
        FindActivePopupManager(),
        "#DAC_LoadoutEquip_Failed_Title",
        "#DAC_LoadoutEquip_Failed_Body",
        nullptr,
        g_bGenericPopupFlag_ecfb90);
    return true;
}

// --- 0x18fe90 (238 B) ---
// src: guess - shows #DAC_LoadoutEquip_Failed popup (client.dll:0x18fe90)
bool ShowLoadoutEquipFailed_18fe90() {
    ShowGenericPopup_942360(
        FindActivePopupManager(),
        "#DAC_LoadoutEquip_Failed_Title",
        "#DAC_LoadoutEquip_Failed_Body",
        nullptr,
        g_bGenericPopupFlag_ecfb92);
    return true;
}

// --- 0x1ff940 (238 B) ---
// src: guess - shows #DAC_LoadoutEquip_Failed popup (client.dll:0x1ff940)
bool ShowLoadoutEquipFailed_1ff940() {
    ShowGenericPopup_942360(
        FindActivePopupManager(),
        "#DAC_LoadoutEquip_Failed_Title",
        "#DAC_LoadoutEquip_Failed_Body",
        nullptr,
        g_bGenericPopupFlag_ecfb94);
    return true;
}

// --- 0x225330 (233 B) ---
// src: guess - shows #dac_settings_language_restart popup (client.dll:0x225330)
bool ShowLanguageRestart_225330() {
    ShowGenericPopup_942360(
        FindActivePopupManager(),
        nullptr,
        "#dac_settings_language_restart",
        nullptr,
        g_bGenericPopupFlag_ecfb95);
    return true;
}

// --- 0x1c35b0 (223 B) ---
// src: guess - returns whether manager matches the active popup manager (client.dll:0x1c35b0)
bool IsActivePopupManager_1c35b0(CUI_PopupManager* pManager) {
    return FindActivePopupManager() == pManager;
}

// --- 0x1c34e0 (203 B) ---
// src: guess - returns the active popup manager (client.dll:0x1c34e0)
CUI_PopupManager* GetActivePopupManager_1c34e0() {
    return FindActivePopupManager();
}
