#include "source2/entity_data_instantiator.h"
#include "source2/server_step_simulation.h"

// src: guess - release step history before erasing the entity from the table.
template <>
void CEntityDataInstantiator<StepSimulationData>::DestroyData(CBaseEntity* entity)
{
    int i = m_Data.Find(entity);
    if (m_Data.IsValidHandle(i)) {
        delete m_Data.m_table[i].m_Data;
        m_Data.RemoveAt(i);
    }
}
