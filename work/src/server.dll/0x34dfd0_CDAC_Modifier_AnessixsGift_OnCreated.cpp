// src: RTTI CDAC_Modifier_AnessixsGift; str "keyword_to_add"
// Real CDAC_Modifier base (dac_modifier.h), KV accessors (KVGetString, ParseSynergyKeyword) are read-only shared headers.
// Member names are guesses derived from the KeyValues key strings.
#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_dac_modifier_jull_happyhour.h"

using namespace DACJullHappyHourDetail;

// ---- 0x34dfd0 (66 B) ----
class CDAC_Modifier_AnessixsGift : public CDAC_Modifier {
public:
    void OnCreated(KeyValues* pKV); // guess: name

    int32_t m_nKeywordToAdd;        // str "keyword_to_add"
};
static_assert(offsetof(CDAC_Modifier_AnessixsGift, m_nKeywordToAdd) == 0x840, "m_nKeywordToAdd");

void CDAC_Modifier_AnessixsGift::OnCreated(KeyValues* pKV) {
    const char* pszKeyword = KVGetString(pKV, "keyword_to_add", "", nullptr, 0);
    m_nKeywordToAdd = ParseSynergyKeyword(pszKeyword);
}
