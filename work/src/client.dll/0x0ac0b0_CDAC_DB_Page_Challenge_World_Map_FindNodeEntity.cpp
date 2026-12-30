// src: RTTI C_DAC_ChallengeMapChallenge, schema client.dll C_DynamicProp base
#include "source2/client_dac_db_page_world_map.h"
#include "source2/client_entity_handle_lookup.h"
#include "source2/client_props.h"

class C_DAC_ChallengeMapChallenge : public C_DynamicProp {};

static constexpr unsigned k_nNodeIdRange = 10000;

// src: guess - client.dll:0x0ac0b0 resolves a world map node to its challenge entity
C_BaseEntity* CDAC_DB_Page_Challenge_World_Map::FindNodeEntity(uint16_t nNode) {
    const auto iNode = m_NodeEntities.FindKey(nNode % k_nNodeIdRange);
    if (iNode == m_NodeEntities.InvalidIndex())
        return nullptr;

    const CEntityHandle* pHandle = &m_NodeEntities[iNode];
    if (!pHandle)
        return nullptr;

    CEntityInstance* pEntity = ClientEntityFromHandle(*pHandle);
    if (auto* pChallenge = dynamic_cast<C_DAC_ChallengeMapChallenge*>(pEntity))
        return pChallenge;
    return nullptr;
}
