// src: client.dll batch 44 (gem-w4 r29) - Battlepass pending purchase popup handler (0x17aeb0)
// Canonical game recipe: --profile valve --toolset 14.29.30148 -- /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include

#include <stddef.h>
#include <stdint.h>

#define PANORAMA_GAME_INLINE_NEW
#include "source2/panorama_event.h"
#include "source2/panorama/panel2d.h"
#include "source2/client_ui_popup.h"

class CUI_PopupManager;

extern CUI_PopupManager* GetActivePopupManager_1c34e0(); // src: client.dll:0x1c34e0

// src: guess - CUtlString subset matching client.dll:0xbf7c40 / 0xbf6cc0
struct CUtlString_17aeb0 {
    const char* m_pString;

    CUtlString_17aeb0() : m_pString(nullptr) {}
    explicit CUtlString_17aeb0(const char* pStr) : m_pString(nullptr) { Set(pStr); }
    ~CUtlString_17aeb0() {
        if (m_pString) {
            panorama::UIEventFree(m_pString);
        }
    }
    void Set(const char* pStr); // src: client.dll:0xbf7c40
    void Purge();               // src: client.dll:0xbf6cc0
};

// src: guess - sound engine subset exposing PlaySoundEvent at slot 12 (+0x60)
class ISoundEngine_111bd40 {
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
    virtual void PlaySoundEvent(
        uint32_t* pOutHandle,
        const char* pszEventName,
        int32_t nEntity,
        bool bFlag,
        int16_t nFlags,
        const void* pParams,
        int32_t nReserved) = 0; // slot 12 (+0x60)
};
extern ISoundEngine_111bd40* g_pSoundEngine_111bd40; // src: client.dll:0x111bd40

// src: guess - Battlepass level purchase popup (sizeof == 0x88, client.dll:0x1b1060)
class CDAC_UI_Popup_BattlepassLevel : public CUI_Popup {
public:
    uint8_t m_nField58[0x0c];
    int32_t m_nTier;     // +0x64
    uint32_t m_nField68; // +0x68
    int32_t m_nCurrent;  // +0x6c
    bool m_bFlag70;      // +0x70
    uint8_t m_nField71[0x07];
    int32_t m_nTarget;   // +0x78
    uint8_t m_nField7c[0x08];
    bool m_bFlag84;      // +0x84
    uint8_t m_nField85[0x03];

    CDAC_UI_Popup_BattlepassLevel(CUI_PopupManager* pMgr); // src: client.dll:0x1b1060
    void Update_1b1550();  // src: client.dll:0x1b1550
    void Refresh_1b27b0(); // src: client.dll:0x1b27b0

    void AdjustTier() {
        if (m_nCurrent <= m_nTarget) {
            if (!m_bFlag84 && m_nTarget > m_nCurrent * 2 && m_nTier + 1 < 2) {
                ++m_nTier;
                Update_1b1550();
                if (m_nCurrent > m_nTarget) {
                    --m_nTier;
                    Update_1b1550();
                }
            }
            Refresh_1b27b0();
        }
    }
};
static_assert(offsetof(CDAC_UI_Popup_BattlepassLevel, m_nTier) == 0x64, "m_nTier");
static_assert(offsetof(CDAC_UI_Popup_BattlepassLevel, m_nCurrent) == 0x6c, "m_nCurrent");
static_assert(offsetof(CDAC_UI_Popup_BattlepassLevel, m_bFlag70) == 0x70, "m_bFlag70");
static_assert(offsetof(CDAC_UI_Popup_BattlepassLevel, m_nTarget) == 0x78, "m_nTarget");
static_assert(offsetof(CDAC_UI_Popup_BattlepassLevel, m_bFlag84) == 0x84, "m_bFlag84");
static_assert(sizeof(CDAC_UI_Popup_BattlepassLevel) == 0x88, "CDAC_UI_Popup_BattlepassLevel size");

static inline void PlayBattlepassPopupSound() {
    if (g_pSoundEngine_111bd40) {
        uint32_t nHandle;
        g_pSoundEngine_111bd40->PlaySoundEvent(
            &nHandle,
            "UL_MusicStinger.BattlepassPopup",
            -1,
            true,
            -1,
            nullptr,
            0);
    }
}

// src: guess - global battlepass purchase state returned by client.dll:0x1008c0
struct BattlepassState_1008c0 {
    uint8_t m_nField00[0x2a];
    bool m_bHasPending; // +0x2a
    uint8_t m_nField2b[0x2d];
    CUtlString_17aeb0 m_strPending; // +0x58
};
extern BattlepassState_1008c0* GetBattlepassState_1008c0(); // src: client.dll:0x1008c0
extern CDAC_UI_Popup_BattlepassLevel* g_pBattlepassPopup_1131f30; // src: client.dll:0x1131f30

// src: guess - consumes pending battlepass purchase string and opens/updates popup (client.dll:0x17aeb0)
bool HandleBattlepassPending_17aeb0(void* pUnused, int32_t bShow) {
    (void)pUnused;
    BattlepassState_1008c0* pState = GetBattlepassState_1008c0();
    if (bShow && pState->m_bHasPending) {
        const char* pPending = pState->m_strPending.m_pString ? pState->m_strPending.m_pString : "";
        CUtlString_17aeb0 strCopy(pPending);
        pState->m_bHasPending = false;
        pState->m_strPending.Purge();

        CDAC_UI_Popup_BattlepassLevel* pPopup = g_pBattlepassPopup_1131f30;
        if (pPopup) {
            pPopup->AdjustTier();
        } else {
            pPopup = new CDAC_UI_Popup_BattlepassLevel(GetActivePopupManager_1c34e0());
            pPopup->m_bFlag70 = false;
            pPopup->Update_1b1550();
            PlayBattlepassPopupSound();
            pPopup->AdjustTier();
            delete pPopup;
        }
    }
    return true;
}
