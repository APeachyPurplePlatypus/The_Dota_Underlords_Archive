// src: RTTI CDAC_Modifier_Magnus_Empower + schema CDAC_Modifier (0x840)
// server.dll RVA 0x156ba0, 84 bytes. Reads two KV ints:
//   this+0x840 : int   "bonus_damage_pct"
//   this+0x844 : float "cleave_damage_pct" (cvtdq2ps int->float store)

#include "../../include/source2/dac_modifier.h"

// Unattributed callee at server.dll RVA 0xbe0a50 (kv int lookup).
// src: FUN_0be0a50
int FUN_0be0a50(void* pKV, const char* pName, int nDefault);

// src: RTTI CDAC_Modifier_Magnus_Empower
class CDAC_Modifier_Magnus_Empower : public CDAC_Modifier
{
public:
    void OnCreated(void* pKV);

    int m_nBonusDamagePct;      // +0x840
    float m_flCleaveDamagePct;  // +0x844
};
static_assert(offsetof(CDAC_Modifier_Magnus_Empower, m_nBonusDamagePct) == 0x840, "m_nBonusDamagePct offset");
static_assert(offsetof(CDAC_Modifier_Magnus_Empower, m_flCleaveDamagePct) == 0x844, "m_flCleaveDamagePct offset");

void CDAC_Modifier_Magnus_Empower::OnCreated(void* pKV)
{
    m_nBonusDamagePct = FUN_0be0a50(pKV, "bonus_damage_pct", 0);
    m_flCleaveDamagePct = static_cast<float>(FUN_0be0a50(pKV, "cleave_damage_pct", 0));
}
