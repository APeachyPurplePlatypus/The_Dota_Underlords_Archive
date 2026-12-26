// src: RTTI CDAC_Ability, server.dll:0xd1ffa0 slot 5, inherited by CDAC_Ability_Enno_PoisonSpin.
#include "source2/tier0_memalloc.h"
#include "source2/server_abilities.h"
#include "source2/dac_game_manager.h"

void Server_EntityInstanceBasePrecache(CEntityInstance*, CEntityPrecacheContext*); // src: server.dll:0xb19690

// src: guess - resolve the named ability definition before base entity precaching.
void CDAC_Ability::Precache(CEntityPrecacheContext* pContext)
{
    const CUtlSymbolLarge name(m_pEntity->m_name);
    m_pAbilityData = const_cast<DAC_AbilityData_t*>(g_pDACGameManager->FindAbilityDefinitionByName(name.String()));
    if (!m_pAbilityData)
        m_pAbilityData = new DAC_AbilityData_t;

    Server_EntityInstanceBasePrecache(this, pContext);
}
