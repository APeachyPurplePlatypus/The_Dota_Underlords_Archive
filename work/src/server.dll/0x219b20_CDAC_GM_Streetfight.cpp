// src: RTTI CDAC_GM_Streetfight, slot 23, server.dll:0x219b20
// src: guess - apply the prestige damage modifier to units on the bot's team.
#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/server_dac_gamerules_w20.h"
#include "source2/dac_npc_modifiers.h"
#include "dac_gamemessages.pb.h"

static const CDACPlayerState* GetCombatPlayer(const CMsgRoundCombat* combat, const CDAC_NPC* pUnit)
{
    PlayerSlot_t slot;
    if (pUnit->m_iTeamNum == 2)
        slot.m_Data = static_cast<uint8_t>(combat->player_player_slot());
    else if (pUnit->m_iTeamNum == 3 && !combat->has_opponent_neutral_wave())
        slot.m_Data = static_cast<uint8_t>(combat->opponent_player_slot());
    if (slot == INVALID_PLAYER_SLOT)
        return nullptr;

    return g_pDACGameRules->GetPlayerState(slot);
}

void CDAC_GM_Streetfight::ApplyPrestigeDamage(CDAC_NPC* pUnit)
{
    const CMsgRoundCombat* combat = g_pDACGameRules->m_pRoundCombat;
    if (!combat || !pUnit)
        return;

    const CDACPlayerState* player = GetCombatPlayer(combat, pUnit);
    if (!player || m_unBotSlot != player->m_unPlayerSlot.m_Data)
        return;

    // src: server.dll:0xfb6e80 (first four entries), 0x219c0d and 0x219c1b.
    const int damage[] = { 0, -25, -35, -45, -55, -65 };
    KeyValues kv("modifier_prestige_damage");
    kv.AddInt("incoming_damage", damage[m_unPrestigeLevel]);
    pUnit->AddNewModifier(pUnit, nullptr, "modifier_prestige_damage", &kv, false);
}
