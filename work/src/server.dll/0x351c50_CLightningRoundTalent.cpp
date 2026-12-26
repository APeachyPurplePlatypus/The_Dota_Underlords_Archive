// src: RTTI CLightningRoundTalent : CDAC_Talent (vtable slot 17, +0x88); str "synergy_level";
//      schema CDAC_Talent (sizeof 0x68, m_pTalentKV +0x58 in server_dac_talent.h).
// Fills a KeyValues with the talent's values: its own KeyValues merged in (what CDAC_Talent's slot 17,
// server.dll:0x34d030, does: "if (m_pTalentKV && pKV) merge"), plus the synergy level it grants. The base
// behaviour is written out here; the original most likely called the header-inline base implementation.
// Recipe: game area, 14.29.30037 valve /d2OptimizeMagicStatics- /fp:fast.

#include "include/w192_dac_kv_modifier.h"
#include "../../include/source2/server_dac_talent.h"

// tier1 KeyValues member at server.dll:0xbe3ab0 (merges pSource's keys into pKV; mode 4 at this call site);
// declared free because the KeyValues class of w174_dac_entity_lookup.h declares only GetInt/GetFloat.
void FUN_be3ab0(KeyValues* pKV, KeyValues* pSource, int nMode);
// tier1 KeyValues::SetInt(const char*, int) at server.dll:0xbe8010 (declared free for the same reason).
void FUN_be8010(KeyValues* pKV, const char* pszKeyName, int nValue);

// ---- CLightningRoundTalent (server.dll:0x351c50, 74 B) ----
class CLightningRoundTalent : public CDAC_Talent {
public:
    void FUN_351c50(KeyValues* pKV); // vtable slot 17 (+0x88)

    int32_t m_nSynergyLevel; // +0x68 ("synergy_level")
};
static_assert(offsetof(CLightningRoundTalent, m_nSynergyLevel) == 0x68, "m_nSynergyLevel");

void CLightningRoundTalent::FUN_351c50(KeyValues* pKV)
{
    if (m_pTalentKV && pKV)
        FUN_be3ab0(pKV, m_pTalentKV, 4);
    if (pKV)
        FUN_be8010(pKV, "synergy_level", m_nSynergyLevel);
}
