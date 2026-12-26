// src: RTTI (.?AVCDAC_Item_AnessixsGift@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_item_anessixs_gift.h);
//      str ("keyword_to_add");
//      reads server_abilities.h & server_entities.h read-only.
// Reconstructed Source 2 server CDAC_Item_AnessixsGift game methods (1 RVA / 181 B):
//   AppendKeywordKV (0x34df00, 181 B).
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_item_anessixs_gift.h"

// guess: name. The value of the level, clamped to the list
static inline const CUtlString& KeywordForLevel(const CUtlVector<CUtlString>& vecKeywords, int32_t nLevel) {
    int32_t nIdx = nLevel - 1;
    if (vecKeywords.Count() == 0) {
        return CUtlString::GetEmptyString();
    }
    int32_t nMax = vecKeywords.Count() - 1;
    const int32_t& rIdx = (nIdx >= nMax) ? nMax : nIdx;
    if (rIdx < 0) {
        return vecKeywords[0];
    }
    return vecKeywords[rIdx];
}

// server.dll:0x34df00 (181 B)
void CDAC_Item_AnessixsGift::AppendKeywordKV(CAnessixModifierKV* pKV) {
    CUtlString sKeyword = KeywordForLevel(m_vecKeywords, m_iLevel);
    Server_AnessixKVSetString(pKV, "keyword_to_add", sKeyword.Get());
}
