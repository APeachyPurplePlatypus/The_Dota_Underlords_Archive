// src: RTTI CDAC_Modifier_Spectre_SpectralDagger_Buff, server.dll:0x30bb40
#include "include/w204_dac_entity_lookup.h"
#include "source2/server_dac_modifier_lifecycle.h"

// src: guess - server.dll:0x2b0a60 computes attack range in board cells.
int GetAttackRange(CDAC_NPC* pUnit);

// src: schema modifierstate
enum modifierstate {
    MODIFIER_STATE_MAGIC_IMMUNE = 9,
    MODIFIER_STATE_NO_UNIT_COLLISION = 23,
};

// src: guess - reject both reserved handles before checking the identity's serial number.
static inline CEntityIdentity* ResolveIdentity(const CConcreteEntityListView* list, const CBaseHandle& handle)
{
    if (!handle.IsValid() || handle.m_Index == 0xfffffffeu)
        return nullptr;
    int entry = EntitySystemEntryIndex(handle);
    CEntityIdentity* chunk = list->m_pChunks[entry / 512];
    CEntityIdentity* identity = chunk ? &chunk[entry % 512] : nullptr;
    if (!identity || identity->m_EHandle != handle.m_Index)
        return nullptr;
    return identity;
}

static inline CDAC_NPC* ResolveParent(const CBaseHandle& handle)
{
    CEntityIdentity* identity = ResolveIdentity(g_pEntityList, handle);
    return ToDACNPC(identity ? identity->m_pInstance : nullptr);
}

// src: guess - slot 2 grants immunity and free movement until the target is in attack range.
void CDAC_Modifier_Spectre_SpectralDagger_Buff::CheckState(CModifierStateFlags* pStates)
{
    if (!m_pTarget || !m_pTarget->IsAlive() || !m_bChasingTarget)
        return;

    if (!ResolveParent(m_hParent)->IsTargetInRange(m_pTarget, GetAttackRange(ResolveParent(m_hParent)))) {
        constexpr uint64_t states = (1ULL << MODIFIER_STATE_MAGIC_IMMUNE) |
                                    (1ULL << MODIFIER_STATE_NO_UNIT_COLLISION);
        pStates->m_nEnabledStates |= states;
        pStates->m_nDisabledStates &= ~states;
    }
}
