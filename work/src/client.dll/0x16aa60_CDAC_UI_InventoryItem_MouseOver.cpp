// src: RTTI .?AVCDAC_UI_InventoryItem@@; handler of the event "DACInventoryMouseOver" (constructor client.dll:0x169040);
//      event "DACShowPrestigeItemTooltip"; enum values: work/protos/dac_gamemessages.proto EDACItemType
#define PANORAMA_GAME_INLINE_NEW
#include "include/p9_dac_ui_inventoryitem.h"
#include "../../include/source2/tier1/configvalue.h"
#include "source2/client_ui_hud_registry_actions.h"
#include "source2/client_dac_input.h"
#include "source2/dac_definitions.h"
#include "source2/dac_game_manager.h"

// src: client.dll:0x014000 (str "dac_ui_input_mode", "Set UI Input Mode ( 0 = touch, 1 = cursor )")
extern CConfigValue<int> dac_ui_input_mode; // src: client.dll:0x1149a78

class CGameRules;
extern CGameRules* g_pGameRules; // src: client.dll:0x118eac0

// guess: class shape, as in 0x13bec0_DACShowPrestigeItemTooltip_MakeEvent.cpp
class DACShowPrestigeItemTooltip {
public:
    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, int a0, int a1); // src: client.dll:0x13bec0 (out of line)
};

enum EDACItemType {
    EDACItemType_Equipment_Offensive = 1,
    EDACItemType_Equipment_Defensive = 2,
    EDACItemType_Equipment_Support = 3,
    EDACItemType_Equipment_Hat = 9,
};

// client.dll:0x16aa60
bool CDAC_UI_InventoryItem::OnInventoryMouseOver() {
    if (dac_ui_input_mode.Get() != 0 && g_pGameRules) {
        const DACItemDef* pItemDef = g_pDACGameManager->FindItemDefinition(m_nItemDef);
        if (pItemDef) {
            if (m_nEntIndex != -1 && m_nItemDef != 0) {
                if (pItemDef->m_eType == EDACItemType_Equipment_Offensive || pItemDef->m_eType == EDACItemType_Equipment_Defensive ||
                    pItemDef->m_eType == EDACItemType_Equipment_Support || pItemDef->m_eType == EDACItemType_Equipment_Hat) {
                    g_ClientUIHudCommandRegistry.DispatchBoardCommand(m_nEntIndex, 0);
                }
            }
            panorama::UIEngine()->DispatchEventAsync(0.0f, DACShowPrestigeItemTooltip::MakeEvent(this, m_nItemDef, m_nOwnerPlayerSlot));
            if (pItemDef->m_vecHighlightKeywords.Count() > 0) {
                g_DACInput.HighlightUnitsWithKeyword(pItemDef->m_vecHighlightKeywords[0]);
                m_bMouseOver = true;
            }
        }
    }
    return true;
}
