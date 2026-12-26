// src: RTTI (.?AVCDAC_Item_Bloodthorn@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_dac_item_bloodthorn.h);
//      reads dac_item_dtors.h and server_entities.h read-only.
// Reconstructed Source 2 server CDAC_Item_Bloodthorn method (1 RVA / 123 B):
//   GetCooldownForLevel (0x2333b0, 123 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_dac_item_bloodthorn.h"

// forceinline: CUtlVector<float> clamped special-value lookup
static __forceinline float Bloodthorn_GetSpecialFloat(const CUtlVector<float>& vec, int32_t nLevel) {
    int32_t nCount = vec.Count();
    if (nCount == 0) {
        return 0.0f;
    }
    const float* pData = vec.Base();
    int32_t nMax = nCount - 1;
    if (nLevel >= nMax) {
        nLevel = nMax;
    }
    if (nLevel < 0) {
        return pData[0];
    }
    return pData[nLevel];
}

// server.dll:0x2333b0 (123 B)
float CDAC_Item_Bloodthorn::GetCooldownForLevel(int32_t nLevel) {
    if (HasSupportGem()) {
        return Bloodthorn_GetSpecialFloat(m_vecSupportCooldown, nLevel);
    }
    return Bloodthorn_GetSpecialFloat(m_vecCooldown, nLevel);
}
