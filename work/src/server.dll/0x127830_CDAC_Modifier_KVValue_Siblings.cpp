// src: RTTI CDAC_Modifier_Abaddon_AphoticShield, CDAC_Modifier_WildAlliance_Roar, CDAC_Modifier_Warlord_Troll_Bonus
//      str "damage_absorb", "attack_speed", "buff_duration", "bash_duration", "bash_percent"
// Real CDAC_Modifier base (dac_modifier.h) and KV accessors (server_dac_modifier_jull_happyhour.h) are read-only.
// Member names are guesses derived from the KeyValues key strings; offsets are asserted below.
#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_dac_modifier_jull_happyhour.h"

using namespace DACJullHappyHourDetail;

void KVSetFloat(KeyValues* pKV, const char* pszKey, float flValue); // src: server.dll:0xbe7f40
void KVSetInt(KeyValues* pKV, const char* pszKey, int32_t nValue);  // src: server.dll:0xbe8010

// ---- 0x127830 (75 B) ----
class CDAC_Modifier_Abaddon_AphoticShield : public CDAC_Modifier {
public:
    void OnCreated(KeyValues* pKV); // guess: name

    int32_t unk840;
    float m_flDamageAbsorb;         // str "damage_absorb"
    int32_t m_nAbsorbedDamage;      // guess: zeroed on create
};
static_assert(offsetof(CDAC_Modifier_Abaddon_AphoticShield, m_flDamageAbsorb) == 0x844, "m_flDamageAbsorb");
static_assert(offsetof(CDAC_Modifier_Abaddon_AphoticShield, m_nAbsorbedDamage) == 0x848, "m_nAbsorbedDamage");

void CDAC_Modifier_Abaddon_AphoticShield::OnCreated(KeyValues* pKV) {
    if (pKV) {
        m_flDamageAbsorb = KVGetFloat(pKV, "damage_absorb", 0.0f);
    }
    m_nAbsorbedDamage = 0;
}

// ---- 0x312f20 (84 B) ----
class CDAC_Modifier_WildAlliance_Roar : public CDAC_Modifier {
public:
    void OnCreated(KeyValues* pKV); // guess: name
    void ApplyRoar();               // src: server.dll:0x313020

    int32_t m_nAttackSpeed;         // str "attack_speed"
    float m_flBuffDuration;         // str "buff_duration"
};
static_assert(offsetof(CDAC_Modifier_WildAlliance_Roar, m_nAttackSpeed) == 0x840, "m_nAttackSpeed");

void CDAC_Modifier_WildAlliance_Roar::OnCreated(KeyValues* pKV) {
    m_nAttackSpeed = KVGetInt(pKV, "attack_speed", 0);
    m_flBuffDuration = KVGetFloat(pKV, "buff_duration", 0.0f);
    ApplyRoar();
}

// ---- 0x14d920 (87 B) ----
class CDAC_Modifier_Warlord_Troll_Bonus : public CDAC_Modifier {
public:
    void FillValues(KeyValues* pKV, int32_t nStacks); // guess: name

    int32_t unk840[6];
    int32_t m_nBashPercent;         // str "bash_percent"
    float m_flBashDuration;         // str "bash_duration"
};
static_assert(offsetof(CDAC_Modifier_Warlord_Troll_Bonus, m_nBashPercent) == 0x858, "m_nBashPercent");
static_assert(offsetof(CDAC_Modifier_Warlord_Troll_Bonus, m_flBashDuration) == 0x85c, "m_flBashDuration");

void CDAC_Modifier_Warlord_Troll_Bonus::FillValues(KeyValues* pKV, int32_t nStacks) {
    KVSetFloat(pKV, "bash_duration", m_flBashDuration);
    KVSetInt(pKV, "bash_percent", nStacks * m_nBashPercent);
}
