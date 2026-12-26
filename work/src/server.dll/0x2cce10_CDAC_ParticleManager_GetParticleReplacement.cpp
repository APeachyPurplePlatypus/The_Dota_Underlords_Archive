// src: RTTI CDAC_ParticleManager, server.dll:0x2cce10 (slot 3).
// src: guess - apply the first particle replacement from the combat player's loadout.
#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/server_dac_particlemgr.h"
#include "source2/server_dac_gamerules_w20.h"
#include "source2/econ_item_system.h"
#include "source2/client_particle_modifier.h"
#include "../../protos/gen/dac_gamemessages.pb.h"

// src: guess - server.dll:0x2d92b0 searches the definition's particle modifiers by name.
const CParticleModifier* FindParticleModifier(const CEconItemDefinition* pDefinition, const char* pszName);

const char* CDAC_ParticleManager::GetParticleReplacement(const char* pszName, CBaseEntity* pEntity)
{
    if (!pEntity || !g_pDACGameRules || !ItemSystem())
        return pszName;

    const CMsgRoundCombat* pCombat = g_pDACGameRules->m_pRoundCombat;
    if (!pCombat)
        return pszName;

    PlayerSlot_t slot;
    if (pEntity->m_iTeamNum == 2)
        slot.m_Data = static_cast<uint8_t>(pCombat->player_player_slot());
    else if (pCombat->has_opponent_player_slot())
        slot.m_Data = static_cast<uint8_t>(pCombat->opponent_player_slot());
    else
        return pszName;

    const CDACPlayerState* pPlayer = g_pDACGameRules->GetPlayerState(slot);
    if (!pPlayer)
        return pszName;

    for (const auto& item : pPlayer->m_vecPlayerLoadout) {
        if (!item.m_unDefIndex)
            continue;
        const auto* pSchema = ItemSystem()->GetItemSchema();
        const auto* pDefinition = pSchema->GetItemDefinition(item.m_unDefIndex, true);
        if (!pDefinition)
            continue;
        const auto* pModifier = FindParticleModifier(pDefinition, pszName);
        if (pModifier)
            return pModifier->m_pszParticleName ? pModifier->m_pszParticleName : "";
    }
    return pszName;
}
