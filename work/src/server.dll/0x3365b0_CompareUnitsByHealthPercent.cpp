// src: V_qsort comparison of a unit list (server.dll:0x336b6b); CBaseEntity::m_iHealth (+0x200), slot 164 GetMaxHealth
#include "../../include/source2/server_entities.h"
#include "../../include/source2/tier0/basetypes.h"

// guess: name
inline int GetHealthPercent(CBaseEntity* pUnit)
{
    return static_cast<int>(static_cast<int64_t>(pUnit->m_iHealth) * 100 / static_cast<uint32_t>(Max(1, pUnit->GetMaxHealth())));
}

// server.dll:0x3365b0 (148 B). guess: name. The unit with the lowest health percentage comes first.
int __cdecl CompareUnitsByHealthPercent(CDAC_NPC* const* ppLeft, CDAC_NPC* const* ppRight)
{
    int nLeft = GetHealthPercent(*ppLeft);
    int nRight = GetHealthPercent(*ppRight);
    if (nLeft < nRight)
        return -1;
    return nLeft > nRight;
}
