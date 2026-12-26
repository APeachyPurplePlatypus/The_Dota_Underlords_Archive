// src: RTTI C_DAC_Banner, schema m_unTeamID. client.dll:0x608ac0.
// src: guess - precache the team's equipped banner or its console override.
#define CLIENT_DLL
#include "dac_gamemessages.pb.h"
#include "source2/client_dac_banner.h"
#include "source2/client_info_visibility_box.h"
#include "source2/dac_client_simulation.h"
#include "source2/tier1/convar.h"
#include "source2/econ_item_system.h"

struct CEntityPrecacheContext {
    CEntityKeyValues* m_pKeyValues;
};

extern void DynamicPropPrecache(C_DynamicProp*, CEntityPrecacheContext*); // 0x606de0
extern bool EntityKeyValueToUInt(const CEntityKeyValues::KeyValueInfo_t*, uint32_t*); // 0x884b0
extern ConVar dac_banner_override; // m_pParent at 0x1154478
extern PlayerSlot_t g_LocalPlayerSlot; // 0x115a7d9
extern PlayerSlot_t g_OpponentSlot; // 0x115a7e4
extern void GetEquippedItemIndex(CDACClientSimulation*, uint32_t*, uint8_t, int, uint16_t); // 0x674d80
extern void PrecacheItemDefinition(const CEconItemDefinition*, CEntityPrecacheContext*); // 0x8ff6a0

static uint8_t GetOpponentSlot() {
    const auto& state = g_DACClientSimulation.m_GameModeState;
    const int mode = g_DACClientSimulation.m_nGameMode;
    if (mode == 5)
        return state.details_sandbox().opponent_player_slot();
    if (mode == 6)
        return state.details_puzzle().opponent_player_slot();
    if (mode == 7)
        return state.details_tutorial().opponent_player_slot();
    return g_OpponentSlot.m_nSlot;
}

static uint32_t GetBannerTeam(CEntityKeyValues* keys) {
    const int key = FindEntityKeyValue(keys, 0xf5845f3bu);
    const auto& values = keys->m_Values;
    const auto& value = key >= 0 ? values[key] : g_NullEntityKeyValue;
    uint32_t team = 0;
    EntityKeyValueToUInt(&value, &team);
    return team;
}

void C_DAC_Banner::Precache(CEntityPrecacheContext* context) {
    DynamicPropPrecache(this, context);
    m_unTeamID = GetBannerTeam(context->m_pKeyValues);
    m_nPlayerSlot = 0;
    if (m_unTeamID == 2) {
        m_nPlayerSlot = g_LocalPlayerSlot.m_nSlot;
    } else if (m_unTeamID == 3) {
        m_nPlayerSlot = GetOpponentSlot();
    }

    uint32_t index = dac_banner_override.GetInt();
    if (!index) {
        uint32_t equipped;
        GetEquippedItemIndex(&g_DACClientSimulation, &equipped, m_nPlayerSlot, 5, 0);
        if (equipped)
            index = equipped;
    }
    m_pBannerItemDef = ItemSystem()->GetItemSchema()->GetItemDefinition(index, true);
    if (m_pBannerItemDef)
        PrecacheItemDefinition(m_pBannerItemDef, context);
}
