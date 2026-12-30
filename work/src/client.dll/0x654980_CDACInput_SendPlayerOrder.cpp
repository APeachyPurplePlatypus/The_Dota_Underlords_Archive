// src: RTTI .?AVCDACInput@@; str "sv_cheats"
#include "dac_gamemessages.pb.h"
#include "source2/client_convar_m_pitch.h"
#include "source2/client_dac_input.h"
#include "source2/client_game_message_handlers.h"
#include "source2/dac_client_player_states.h"

const int k_nGameModeSandbox = 5; // guess: name (orders for other players need no cheats in this mode)

static inline bool CanOverrideOrderSlot() {
    if (g_DACClientSimulation.m_nGameMode == k_nGameModeSandbox)
        return true;
    if (!g_pMpitchSvCheats)
        g_pMpitchSvCheats = g_pMpitchCvarSystem->FindVar("sv_cheats");
    return g_DACClientSimulation.m_bInDeveloperMode || g_pMpitchSvCheats->m_pParent->m_nValue;
}

// src: guess - An explicit input slot takes priority over the simulation slot.
static inline bool GetSpoofPlayerSlot(uint8_t unInputSlot, PlayerSlot_t& slot) {
    slot.m_nSlot = unInputSlot;
    if (slot.m_nSlot != 0)
        return true;
    const PlayerSlot_t localSlot = GetLocalPlayerSlot();
    slot.m_nSlot = g_DACClientSimulation.m_nUnkc09;
    return !(localSlot == slot);
}

// src: guess - client.dll:0x654980 sends the player order with an optional slot override.
void CDACInput::SendPlayerOrder(CMsgPlayerOrder& msg, bool bAllowSpoof) {
    if (bAllowSpoof && g_DACClientSimulation.m_bIsListenServerGame && CanOverrideOrderSlot()) {
        PlayerSlot_t slot;
        if (GetSpoofPlayerSlot(m_unSpoofPlayerSlot, slot))
            msg.set_spoof_player_slot(slot.m_nSlot);
    }
    GetDACGameMessageRegistry()->SendMessageToServer(k_EMsgPlayerOrder, msg);
}
