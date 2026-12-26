// src: client.dll batch 38 (gem-w4 r24) - 0x115930 (474 B)
// Canonical game recipe: --profile valve --toolset 14.29.30148 -- /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include

#include <stddef.h>
#include <stdint.h>

#define PANORAMA_GAME_INLINE_NEW
#include "source2/panorama_event.h"
#include "source2/panorama/panel2d.h"
#include "source2/client_battlepass_cache.h"

extern CUIEventType g_EventType_10a8b08; // src: client.dll:0x10a8b08
extern CUIEventType g_EventType_DACBattlepassLevelBuyPressed; // src: str "DACBattlepassLevelBuyPressed" (client.dll:0x10a8b00)

static inline panorama::CPanoramaSymbol EventTypeToSym_115930(CUIEventType t) {
    panorama::CPanoramaSymbol s;
    s.m_nId = t.m_nValue;
    return s;
}

// src: RTTI .?AVCDAC_UI_BattlepassLevel@@ (client.dll:0xd1c698, 0x115930, 474 B)
class CDAC_UI_BattlepassLevel : public panorama::CPanel2D {
public:
    int32_t m_nField20;   // +0x20
    int32_t m_nField24;   // +0x24
    int32_t m_nField28;   // +0x28
    uint16_t m_unField2C; // +0x2c
    uint8_t m_bField2E;   // +0x2e

    CDAC_UI_BattlepassLevel(const char* pchID, panorama::IUIPanel* pParent);

    bool OnEvent_116000(); // src: client.dll:0x116000
    bool OnEvent_116010(); // src: client.dll:0x116010
    void InitLevel_115b50(); // src: client.dll:0x115b50
};
static_assert(sizeof(CDAC_UI_BattlepassLevel) == 0x30, "CDAC_UI_BattlepassLevel size");

CDAC_UI_BattlepassLevel::CDAC_UI_BattlepassLevel(const char* pchID, panorama::IUIPanel* pParent)
    : panorama::CPanel2D(pParent ? static_cast<panorama::CPanel2D*>(pParent->ClientPtr()) : nullptr, pchID),
      m_nField20(-1),
      m_nField24(1),
      m_nField28(1),
      m_unField2C(0),
      m_bField2E(0) {
    m_pPanel->LoadLayout("file://{resources}/layout/dac_ui_battlepass_level.xml", false, false);
    if (g_pUIEngine) {
        g_pUIEngine->RegisterForUnhandledEvent(
            EventTypeToSym_115930(g_EventType_10a8b08),
            panorama::UtlMakeDelegate(this, &CDAC_UI_BattlepassLevel::OnEvent_116000));
    }
    if (g_pUIEngine) {
        g_pUIEngine->RegisterEventHandler(
            EventTypeToSym_115930(g_EventType_DACBattlepassLevelBuyPressed),
            this,
            panorama::UtlMakeDelegate(this, &CDAC_UI_BattlepassLevel::OnEvent_116010));
    }
    m_unField2C = GetBattlepassCache().m_nEventID.m_nValue;
    InitLevel_115b50();
}

// src: guess - panel factory for CDAC_UI_BattlepassLevel (client.dll:0x115930)
CDAC_UI_BattlepassLevel* CreateDACUIBattlepassLevel_115930(const char* pchID, panorama::IUIPanel* pParent) {
    return new CDAC_UI_BattlepassLevel(pchID, pParent);
}
