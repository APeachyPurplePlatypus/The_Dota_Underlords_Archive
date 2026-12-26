// src: RTTI CDAC_Modifier_Puzzle_ForceKillCount (base CDAC_Modifier; vtable slot 68 OnCreated(KeyValues*));
//      str "kills", "modifier_brawny", "modifier_refresh", "stack_count", "duration"
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast /volatileMetadata-.
#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/server_dac_gamerules_w20.h"
#include "source2/dac_modifier.h"
#include "source2/server_dac_underlord_thinker.h"
#include "source2/tier1/keyvalues.h"
#include "include/dac_modifier_events.h"
#include "dac_gamemessages.pb.h"

static const CDACPlayerState* GetCombatPlayerForUnit(const CDAC_NPC* pUnit)
{
    const CMsgRoundCombat* pCombat = g_pDACGameRules->m_pRoundCombat;
    if (!pCombat || !pUnit)
        return nullptr;

    PlayerSlot_t slot;
    if (pUnit->m_iTeamNum == 2)
        slot.m_Data = static_cast<uint8_t>(pCombat->player_player_slot());
    else if (pUnit->m_iTeamNum == 3 && !pCombat->has_opponent_neutral_wave())
        slot.m_Data = static_cast<uint8_t>(pCombat->opponent_player_slot());
    if (slot == INVALID_PLAYER_SLOT)
        return nullptr;

    return g_pDACGameRules->GetPlayerState(slot);
}

class CDAC_Modifier_Puzzle_ForceKillCount : public CDAC_Modifier {
public:
    void OnCreated(KeyValues* pKV) override;
};

// src: guess - pointer-iterated GetPlayerStateForModify (matches server.dll:0x2f303b..0x2f3069 + 0x2f3149)
static inline CDACPlayerState* GetMutablePlayerState(CDACGameRules* pRules, PlayerSlot_t slot)
{
    CDACPlayerState** pCur = pRules->m_vecPlayerStates.Base();
    CDACPlayerState** pEnd = pCur + pRules->m_vecPlayerStates.Count();
    for (; pCur != pEnd; ++pCur) {
        CDACPlayerState* pPlayer = *pCur;
        if (slot.m_Data == pPlayer->m_unPlayerSlot.m_Data) {
            ++pPlayer->m_nChangeNumber;
            return pPlayer;
        }
    }
    return nullptr;
}

// src: RTTI CDAC_Modifier_Puzzle_ForceKillCount vtable slot 68 (+0x220)
// server.dll:0x2f2eb0 (677 B)
void CDAC_Modifier_Puzzle_ForceKillCount::OnCreated(KeyValues* pKV)
{
    int nKills = pKV->GetInt("kills", 0);
    GetModifierParent(this)->m_flTotalKills = static_cast<float>(nKills);

    const CDACPlayerState* pPlayerState = GetCombatPlayerForUnit(GetModifierParent(this));
    if (pPlayerState) {
        GetMutablePlayerState(g_pDACGameRules, pPlayerState->m_unPlayerSlot)->m_flBrawnyKills = static_cast<float>(nKills);
    }

    CDAC_Modifier* pBrawny = GetModifierParent(this)->m_pModifierManager->FindModifierByName("modifier_brawny", nullptr);
    if (pBrawny) {
        KeyValues kv("modifier_refresh");
        kv.SetInt("stack_count", pBrawny->m_iStackCount);
        kv.SetInt("duration", static_cast<int>(pBrawny->GetDuration()));
        pBrawny->FUN_2a42d0(&kv, nullptr, nullptr);
    }
}
