#include <string.h>

#include "source2/client_particle_system.h"
#include "source2/client_game_rules.h"
#include "source2/entity_handle_parts.h"
#include "source2/entity_instance_iter.h"

static CEntityInstance* FindControlPointEntity(const char* name, C_ParticleSystem* system)
{
    EntityInstanceByNameIter_t byName(nullptr, name, system, nullptr, nullptr, nullptr, ENTITY_ITER_OVER_ACTIVE);
    if (CEntityInstance* entity = byName.Next())
        return entity;

    EntityInstanceByClassIter_t byClass(nullptr, name, nullptr, ENTITY_ITER_OVER_ACTIVE);
    if (CEntityInstance* entity = byClass.Next())
        return entity;

    return g_pGameRules ? g_pGameRules->FindEntityByName(nullptr, name, system, nullptr, nullptr) : nullptr;
}

// Networked setters suppress redundant writes. The array setter compares the element representation.
template <typename T>
static void SetNetworkedValue(T& field, const T& value)
{
    if (field != value)
        field = value;
}

template <typename T, size_t N>
static void SetNetworkedElement(T (&values)[N], int index, const T& value)
{
    if (memcmp(&values[index], &value, sizeof(T)) != 0)
        values[index] = value;
}

// src: guess - starts an inactive particle system and binds its named control points.
void C_ParticleSystem::StartParticleSystem()
{
    if (!IsEntityInterpolating() || m_bActive)
        return;

    SetNetworkedValue(m_flStartTime, ReadClientCurTime());
    SetNetworkedValue(m_bActive, true);

    for (int i = 0; i < 64; ++i) {
        const char* name = m_iszControlPointNames[i].m_pString;
        if (!name)
            continue;

        CEntityInstance* entity = FindControlPointEntity(name, this);
        if (!entity)
            continue;

        SetNetworkedElement(m_hControlPointEnts, i, HandleFromEntity(entity));
    }

    UpdateParticleEffectState();
}
