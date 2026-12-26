// src: RTTI - CBaseEntity slot 68, inherited by CDevtestHierarchy (server.dll 0x7d95a0).
// src: guess - ShouldTransmit checks the cached entity policy before consulting the recipient's team.
#include "source2/server_entities.h"

static int32_t s_nUpdateTransmitStateDepth; // src: server.dll:0x1298bdc

int CBaseEntity::ShouldTransmit(const CCheckTransmitInfo* pInfo) {
    if (pInfo->m_bIsLowViolence && m_bDisableLowViolence)
        return 8;

    auto getTransmitFlags = [this]() -> uint32_t {
        if (!m_pEntity)
            return 8;
        if (m_NetworkTransmitComponent.m_bTransmitStateCached)
            return m_NetworkTransmitComponent.m_nTransmitFlags;

        ++s_nUpdateTransmitStateDepth;
        uint32_t flags = UpdateTransmitState();
        --s_nUpdateTransmitStateDepth;
        return flags;
    };

    int policy = getTransmitFlags() & 0x1c;
    if (policy)
        return policy;

    CTeam* team = static_cast<CTeam*>(pInfo->m_pTeam);
    if (team) {
        policy = team->ShouldTransmitEntity(pInfo, this);
        if (policy)
            return policy;
    }
    return 16;
}
