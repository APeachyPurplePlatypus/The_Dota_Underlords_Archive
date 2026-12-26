// Console commands of the DAC game rules file (dac_gamerules.cpp): each definition is the public Source SDK
// CON_COMMAND form (registration object + callback from one definition).
// src: str "dac_kill_player" / "dac_kill_player_next_combat" / "dac_injure_player" and their help strings; the
//      registration initialisers server.dll:0x15f10 / 0x15f60 / 0x15fb0 name the callbacks 0x1a42d0 / 0x1a4380 /
//      0x1a43e0 (consecutive in the file, after dac_equip_item 0x1a4160, which is not reconstructed here).
#include <stdlib.h>
#include "source2/server_dac_gamerules_w20.h"
#include "source2/client_command_args.h"
#include "source2/legacy/concommand.h"

// server.dll:0x1a42d0 - dac_kill_player <slot>
CON_COMMAND(dac_kill_player, "Set the health of a player to 0.")
{
    if (args.ArgC() < 2)
        return;

    PlayerSlot_t unPlayerSlot{ (uint8_t)atoi(args[1]) };
    CDACPlayerState* pPlayerState = g_pDACGameRules->GetPlayerStateForModify(unPlayerSlot);
    if (!pPlayerState)
        return;

    pPlayerState->TakeDamage(pPlayerState->m_pHealth->m_nHealth, 0);
}

// server.dll:0x1a4380 - dac_kill_player_next_combat <slot>
CON_COMMAND(dac_kill_player_next_combat, "Next combat, the player will take 100 damage")
{
    if (args.ArgC() < 2)
        return;

    PlayerSlot_t unPlayerSlot{ (uint8_t)atoi(args[1]) };
    CDACPlayerState* pPlayerState = g_pDACGameRules->GetPlayerStateForModify(unPlayerSlot);
    if (!pPlayerState)
        return;

    pPlayerState->m_nDevNextCombatTakeDamage = 1000000;
}

// server.dll:0x1a43e0 - dac_injure_player <slot> <amount>
CON_COMMAND(dac_injure_player, "Reduce the health of a player by..")
{
    if (args.ArgC() < 3)
        return;

    int nPlayerSlot = atoi(args[1]);
    int nDamageAmount = atoi(args[2]);
    CDACPlayerState* pPlayerState = g_pDACGameRules->GetPlayerStateForModify(PlayerSlot_t{ (uint8_t)nPlayerSlot });
    if (!pPlayerState)
        return;

    pPlayerState->TakeDamage(nDamageAmount, 0);
}
