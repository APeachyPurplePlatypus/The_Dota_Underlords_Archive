// src: RTTI (.?AVCDAC_Item_BloodboundHat@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_dac_item_bloodbound_hat.h);
//      str ("health_bonus", "synergy_priority", "keyword_to_add");
//      reads dac_item_dtors.h and server_entities.h read-only.
// Reconstructed Source 2 server CDAC_Item_BloodboundHat method (1 RVA / 327 B):
//   PopulateIntrinsicModifierKV (0x236b40, 327 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_dac_item_bloodbound_hat.h"

static inline int32_t Bloodbound_GetSpecialInt(const CUtlVectorRaw& vec, int32_t nLevel) {
    int32_t nIdx = nLevel - 1;
    if (vec.m_Size == 0) {
        return 0;
    }
    int32_t nMax = vec.m_Size - 1;
    const int32_t& rIdx = (nIdx >= nMax) ? nMax : nIdx;
    if (rIdx < 0) {
        return static_cast<const int32_t*>(vec.m_Memory.m_pMemory)[0];
    }
    return static_cast<const int32_t*>(vec.m_Memory.m_pMemory)[rIdx];
}

static inline const CBloodboundUtlString& Bloodbound_GetSpecialString(const CUtlVectorRaw& vec, int32_t nLevel) {
    int32_t nIdx = nLevel - 1;
    if (vec.m_Size == 0) {
        return Server_GetEmptyUtlString();
    }
    int32_t nMax = vec.m_Size - 1;
    const int32_t& rIdx = (nIdx >= nMax) ? nMax : nIdx;
    if (rIdx < 0) {
        return static_cast<const CBloodboundUtlString*>(vec.m_Memory.m_pMemory)[0];
    }
    return static_cast<const CBloodboundUtlString*>(vec.m_Memory.m_pMemory)[rIdx];
}

// server.dll:0x236b40 (327 B)
void CDAC_Item_BloodboundHatOps::PopulateIntrinsicModifierKV(KeyValues* pKV) {
    Server_BloodboundKVSetInt(pKV, "health_bonus", Bloodbound_GetSpecialInt(m_vecSpecial[0], m_iLevel));
    Server_BloodboundKVSetInt(pKV, "synergy_priority", Bloodbound_GetSpecialInt(m_vecSpecial[1], m_iLevel));
    const CBloodboundUtlString& rStr = Bloodbound_GetSpecialString(m_vecSpecial[2], m_iLevel);
    CBloodboundUtlString strKeyword;
    strKeyword.m_pString = nullptr;
    Server_UtlStringSet(&strKeyword, rStr.m_pString ? rStr.m_pString : "");
    Server_BloodboundKVSetString(pKV, "keyword_to_add", strKeyword.m_pString ? strKeyword.m_pString : "");
    if (strKeyword.m_pString) {
        Server_UtlStringPurge(&strKeyword);
    }
}
