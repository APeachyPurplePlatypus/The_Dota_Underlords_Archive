#include "source2/client_entities.h"
#include "source2/mathlib_vecmat.h"

using CellOrigin = CNetworkOriginCellCoordQuantizedVector;

// src: guess - the entity system selects its current transform or the identity matrix.
class CGameEntitySystem;
extern CGameEntitySystem* g_pGameEntitySystem; // server 0x12538a0, client 0x111b040
const matrix3x4_t& GetEntityTransform(CGameEntitySystem* system); // server 0xb27720, client 0xa55200
extern const Vector g_vecDefaultOrigin; // server 0x12557a0, client 0x111d0b0

// src: guess - notify the owner using a byte offset relative to the embedded origin.
static void ReportChange(CellOrigin* origin, const void* field)
{
    if (origin->m_pChainEntity) {
        auto offset = static_cast<const char*>(field) - reinterpret_cast<const char*>(origin);
        origin->m_pChainEntity->NetworkStateChanged(origin, static_cast<uint32_t>(offset), -1, -1);
    }
}

// src: guess - transform a nullable vector and update both network fields for each changed axis.
bool SetTransformedCellOrigin(void*, CellOrigin* origin, void*, const Vector* const* input)
{
    Vector value = *input ? **input : g_vecDefaultOrigin;
    const matrix3x4_t& transform = GetEntityTransform(g_pGameEntitySystem);
    Vector transformed;
    VectorTransform(&value, transform, &transformed);
    value = transformed;

    for (int axis = 0; axis < 3; ++axis) {
        if (value[axis] != origin->m_vecValue[axis]) {
            origin->m_vecValue[axis] = value[axis];
            origin->UpdateCell(axis);
            ReportChange(origin, axis == 0 ? origin->m_vecX : axis == 1 ? origin->m_vecY : origin->m_vecZ);
            ReportChange(origin, axis == 0 ? &origin->m_cellX : axis == 1 ? &origin->m_cellY : &origin->m_cellZ);
        }
    }
    return true;
}
