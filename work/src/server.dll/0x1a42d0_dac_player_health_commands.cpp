// Console commands "dac_kill_player" / "dac_injure_player" (dac_gamerules.cpp)
// src: str "dac_kill_player" (registration server.dll:0x015f10 names FUN_1a42d0 as its callback); the command after
//      it takes a slot and an amount and expands the same CDACPlayerState::TakeDamage (assert site server.dll:0xde62d0)
#include <stdlib.h>
#include "../../include/source2/server_dac_gamerules_w20.h"
#include "../../include/source2/client_command_args.h"

// FUN_1a42d0: dac_kill_player <slot>
void CC_DAC_KillPlayer(const CCommandContext& context, const CCommand& args)
{
    if (args.ArgC() < 2)
        return;

    PlayerSlot_t unPlayerSlot{ (uint8_t)atoi(args[1]) };
    CDACPlayerState* pPlayerState = g_pDACGameRules->GetPlayerStateForModify(unPlayerSlot);
    if (!pPlayerState)
        return;

    pPlayerState->TakeDamage(pPlayerState->m_pHealth->m_nHealth, 0);
}

// FUN_1a43e0: dac_injure_player <slot> <amount>
void CC_DAC_InjurePlayer(const CCommandContext& context, const CCommand& args)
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
