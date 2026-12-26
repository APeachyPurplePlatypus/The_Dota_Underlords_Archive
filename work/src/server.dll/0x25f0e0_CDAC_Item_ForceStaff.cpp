// src: RTTI (.?AVCDAC_Item_ForceStaff@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_dac_item_force_staff.h);
//      reads dac_item_dtors.h and server_entities.h read-only.
// Reconstructed Source 2 server CDAC_Item_ForceStaff methods (2 RVAs / 193 B):
//   GetBonusPushDistance (0x25f0e0, 94 B), GetBonusPushDuration (0x25f140, 99 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_dac_item_force_staff.h"

template <typename T>
static inline T ForceStaff_GetSpecialForLevel(const CUtlVectorRaw& vec, int32_t nLevel) {
    int32_t nIdx = nLevel - 1;
    if (vec.m_Size == 0) {
        return static_cast<T>(0);
    }
    int32_t nMax = vec.m_Size - 1;
    const int32_t& rIdx = (nIdx >= nMax) ? nMax : nIdx;
    if (rIdx < 0) {
        return static_cast<const T*>(vec.m_Memory.m_pMemory)[0];
    }
    return static_cast<const T*>(vec.m_Memory.m_pMemory)[rIdx];
}

// server.dll:0x25f0e0 (94 B)
int32_t CDAC_Item_ForceStaffOps::GetBonusPushDistance() {
    if (HasDefensiveGem()) {
        return ForceStaff_GetSpecialForLevel<int32_t>(m_vecSpecial[1], m_iLevel);
    }
    return 0;
}

// server.dll:0x25f140 (99 B)
float CDAC_Item_ForceStaffOps::GetBonusPushDuration() {
    if (HasDefensiveGem()) {
        return ForceStaff_GetSpecialForLevel<float>(m_vecSpecial[2], m_iLevel);
    }
    return 0.0f;
}
