// src: vtable slot 254 of CBaseAnimating (server.dll:0x6f9690); public Source SDK game/server/baseanimating.cpp CBaseAnimating::Ignite
#include "source2/entity_io.h"
#include "source2/server_entities.h"

enum { FL_ONFIRE = 1 << 27 }; // src: server.dll:0x7d8a60 (RemoveFlag)

// src: public Source SDK baseentity.h
static inline bool HasFlag(const CBaseEntity* pEntity, uint32_t nFlag) { return (pEntity->m_fFlags & nFlag) != 0; }

// server.dll:0x6f9690 (107 B)
void CBaseAnimating::Ignite(float flFlameLifetime, bool bNPCOnly, float flSize, bool bCalledByLevelDesigner) {
    if (HasFlag(this, FL_ONFIRE))
        return;

    // Right now this prevents stuff we don't want to catch on fire from catching on fire.
    if (bNPCOnly && !m_bIsNPC)
        return;

    m_OnIgnite.FireOutput(this, this);
}
