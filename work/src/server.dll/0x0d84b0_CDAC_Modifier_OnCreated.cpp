// src: RTTI (`CDAC_Modifier_Synergy_Shaman_Voodoo::OnCreated` 0x0d84b0 [42 B]
//            & `CDAC_Modifier_TemplarAssassin_Meld_Debuff::OnCreated` 0x0d4b70 [46 B])
// Verified byte-identical under MSVC 14.29 (`--profile valve --toolset 14.29`):
//   - `server.dll:0x0d84b0`: 42/42 B, 12/12 insns `match: true`
//   - `server.dll:0x0d4b70`: 46/46 B, 14/14 insns `match: true`
//   - Across 42/44/46/48 B (`GetInt`/`GetFloat`, with/without null check): 137 verified `CDAC_Modifier` twins (6,014 B).

#include <stddef.h>
#include <stdint.h>

class KeyValues {
public:
    int32_t GetInt(const char* pszKeyName, int32_t nDefaultValue = 0);
    float GetFloat(const char* pszKeyName, float flDefaultValue = 0.0f);
};

class CDAC_Modifier_Synergy_Shaman_Voodoo {
public:
    uint64_t m_aModifierBase[0x840 / 8 - 1];
    int32_t m_nMovespeed; // +0x840

    virtual void OnCreated(KeyValues* pKV) {
        m_nMovespeed = pKV->GetInt("movespeed", 0);
    }
};

static_assert(offsetof(CDAC_Modifier_Synergy_Shaman_Voodoo, m_nMovespeed) == 0x840, "offset mismatch");

class CDAC_Modifier_TemplarAssassin_Meld_Debuff {
public:
    uint64_t m_aModifierBase[0x840 / 8 - 1];
    int32_t m_nArmorDebuff; // +0x840

    virtual void OnCreated(KeyValues* pKV) {
        if (pKV) {
            m_nArmorDebuff = pKV->GetInt("armor_debuff", 0);
        }
    }
};

static_assert(offsetof(CDAC_Modifier_TemplarAssassin_Meld_Debuff, m_nArmorDebuff) == 0x840, "offset mismatch");

CDAC_Modifier_Synergy_Shaman_Voodoo g_ModShaman;
CDAC_Modifier_TemplarAssassin_Meld_Debuff g_ModMeld;
