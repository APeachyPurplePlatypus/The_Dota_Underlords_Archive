// src: RTTI .?AVCDAC_UI_Puzzle_Shop@@, str "dac_puzzle_shop" at client.dll:0x1dc377
#include "source2/dac_client_player_states.h"
#include "source2/client_ui_puzzle_shop.h"

class C_GameRules;
extern C_GameRules* g_pGameRules; // src: client.dll:0x118eac0

// src: explicit instantiation at client.dll:0x6ac3b0
extern template int CUtlHashMapLarge<PlayerSlot_t, CMsgPublicPlayerState*>::Find(const PlayerSlot_t&) const;

// src: RTTI CDACInput, constructed by client.dll:0x64e720
class CDACInput {
public:
    void SetInputMode(int mode, bool onlyIfChanged); // src: guess - client.dll:0x64f1a0
};
extern CDACInput g_DACInput; // src: client.dll:0x1158aa0

// src: str DACUpdateLocalPlayerData (symbol 0x10a8cac, registration at client.dll:0x1dc6b2)
bool CDAC_UI_Puzzle_Shop::OnUpdateLocalPlayerData()
{
    if (!g_pGameRules)
        return true;

    RefreshPlayerState();
    const PlayerSlot_t slot = GetLocalPlayerSlot();
    g_DACClientSimulation.m_mapPublicPlayerStates.Find(slot);
    UpdateAllianceShop();
    if (m_pPanel->HasClass("Visible"))
        g_DACInput.SetInputMode(3, true);
    return true;
}
