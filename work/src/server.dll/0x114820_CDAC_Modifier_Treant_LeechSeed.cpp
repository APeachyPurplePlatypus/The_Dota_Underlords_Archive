// src: RTTI (.?AVCDAC_Modifier_Treant_LeechSeed@@ in server.dll:0x114820, 210 B)
//      str "leech_damage", "damage_interval", "radius", "projectile_speed", "movement_slow"
//      server.dll:0xbe0a50 (KeyValues::GetInt), server.dll:0xbe0910 (KeyValues::GetFloat)

#include "include/dac_modifier_events.h"

class KeyValues {
public:
    float GetFloat(const char* pKeyName, float flDefault); // src: server.dll:0xbe0910
    int GetInt(const char* pKeyName, int nDefault);        // src: server.dll:0xbe0a50
};

class CDAC_Modifier_Treant_LeechSeed : public CDAC_Modifier {
public:
    virtual void OnIntervalThink();         // slot 67 (+0x218)
    virtual void OnCreated(KeyValues* pKV); // src: server.dll:0x114820 (slot 68)

    int32_t m_nLeechDamage;     // +0x840 str "leech_damage"
    float m_flDamageInterval;   // +0x844 str "damage_interval"
    int32_t m_nRadius;          // +0x848 str "radius"
    int32_t m_nProjectileSpeed; // +0x84c str "projectile_speed"
    int32_t m_nMovementSlow;    // +0x850 str "movement_slow"
};
static_assert(offsetof(CDAC_Modifier_Treant_LeechSeed, m_nLeechDamage) == 0x840, "m_nLeechDamage");
static_assert(offsetof(CDAC_Modifier_Treant_LeechSeed, m_flDamageInterval) == 0x844, "m_flDamageInterval");
static_assert(offsetof(CDAC_Modifier_Treant_LeechSeed, m_nRadius) == 0x848, "m_nRadius");
static_assert(offsetof(CDAC_Modifier_Treant_LeechSeed, m_nProjectileSpeed) == 0x84c, "m_nProjectileSpeed");
static_assert(offsetof(CDAC_Modifier_Treant_LeechSeed, m_nMovementSlow) == 0x850, "m_nMovementSlow");

// server.dll:0x114820 (210 B)
void CDAC_Modifier_Treant_LeechSeed::OnCreated(KeyValues* pKV) {
    m_nLeechDamage = pKV->GetInt("leech_damage", 0);
    m_flDamageInterval = pKV->GetFloat("damage_interval", 0.0f);
    m_nRadius = static_cast<int32_t>(pKV->GetFloat("radius", 0.0f));
    m_nProjectileSpeed = static_cast<int32_t>(pKV->GetFloat("projectile_speed", 0.0f));
    m_nMovementSlow = pKV->GetInt("movement_slow", 0);
    OnIntervalThink();
    m_flThinkTimeAccumulator = 0.0f;
    m_flThinkInterval = static_cast<float>(m_flDamageInterval + 0.01);
}
